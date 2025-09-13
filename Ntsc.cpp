#include <memory.h>
#include <pico/stdlib.h>
#include <hardware/clocks.h>
#include <hardware/pwm.h>
#include <hardware/dma.h>
#include <tusb.h>
#include "Ntsc.h"
#include "Color.h"
#include "Sound.h"

static constexpr auto XResolution = TileWidth * VramWidth;
static constexpr auto YResolution = TileHeight * VramHeight;
static constexpr auto DmaChannelCount = 2;
static constexpr auto SamplesPerRaster = 908; // 227 * 4
static constexpr auto PwmCycle = Config::SystemClock * 1000 / 14318181;
static constexpr auto RasterCount = 262;
static constexpr auto VSyncRasterCount = 10;
static constexpr auto BlankingRasterCount = 24 + (26 - VramHeight) * TileHeight;
static constexpr auto HSyncLength = 68; // Approximately 4.7μsec
static constexpr auto HStartPosition = HSyncLength + 120;

static Color colors[ColorCount];
static int dmaChannels[DmaChannelCount];
static uint16_t dmaBuffer[DmaChannelCount][SamplesPerRaster] __attribute__ ((aligned (4)));
static volatile uint16_t currentRaster;
static volatile int currentY;
static volatile uint8_t* pTileRow;
static volatile int yMod;


uint8_t Vram[VramWidth * VramHeight];
uint8_t TilePattern[SpritePatternSize * 256];
uint8_t SpritePattern[SpritePatternSize * 64];
SpriteAttribute SpriteAttributes[MaxSpriteCount];

static void MakeDmaBuffer(uint16_t* pBuffer, uint16_t raster)
{
    auto p = pBuffer;
    if (raster < 2) {
        // VSync
        for (auto i = 0; i < SamplesPerRaster - HSyncLength; ++i) {
            *p++ = 0;
        }
        while (p < pBuffer + SamplesPerRaster) {
            *p++ = 2;
        } 
    }
    else if(raster == VSyncRasterCount || raster == VSyncRasterCount + 1) {
        // HSync & Color Burst
        for (auto i = 0; i < HSyncLength; ++i) {
            *p++ = 0;
        }
        for (auto i = 0; i < 8; ++i) {
            *p++ = 2;
        }
        for (auto i = 0; i < 9; ++i) {
            *p++ = 2;
            *p++ = 1;
            *p++ = 2;
            *p++ = 3;
        }
        while (p < pBuffer + SamplesPerRaster) {
            *p++ = 2;
        } 
    }
    else if (
        raster >= VSyncRasterCount + BlankingRasterCount &&
        raster < VSyncRasterCount + BlankingRasterCount + YResolution
    ) {
        static uint8_t lineBuffer[XResolution];
        if (raster == VSyncRasterCount + BlankingRasterCount) {
            currentY = 0;
            pTileRow = Vram;
            yMod = 0;
        }
        {
            auto pLine = lineBuffer;
            auto pTile = pTileRow;
            for (auto tileX = 0; tileX < VramWidth; ++tileX) {
                auto pPattern = TilePattern + (static_cast<uint16_t>(*pTile++) << 4);
                pPattern += ((currentY & 7) << 1);
                auto b = *pPattern++;
                *pLine++ = b >> 4;
                *pLine++ = b & 0x0f;
                b = *pPattern++;
                *pLine++ = b >> 4;
                *pLine++ = b & 0x0f;
            }
        }
        {
            auto horizontalCount = 0;
            auto pSprite = SpriteAttributes + MaxSpriteCount;
            for (auto i = 0; i < MaxSpriteCount; ++i) {
                --pSprite;
                uint8_t yOffset = currentY - pSprite->y;
                if (yOffset < SpriteHeight) {
                    uint8_t x = pSprite->x;
                    auto pPattern = SpritePattern +
                        (static_cast<uint16_t>(pSprite->pattern) << 6);
                    pPattern += yOffset << 2;
                    for (auto j = 0; j < SpriteWidth / 2; ++j) {
                        auto b = *pPattern; //0x44; //
                        if (x < XResolution) {
                            auto dot = b >> 4;
                            if (dot != 0) {
                                lineBuffer[x] = dot;
                            }
                        }
                        ++x;
                        if (x < XResolution) {
                            auto dot = b & 0x0f;
                            if (dot != 0) {
                                lineBuffer[x] = dot;
                            }
                        }
                        ++x;
                        ++pPattern;
                    }
                    if (++horizontalCount >= MaxHorizontalSpriteCount) {
                        break;
                    }
                }
            }
        }
        {
            auto pLine = lineBuffer;
            p += HStartPosition;
            for (auto i = 0; i < XResolution; ++i) {
                const auto& color = colors[*pLine++];
                *p++ = color.Values()[0];
                *p++ = color.Values()[1];
                *p++ = color.Values()[2];
                *p++ = color.Values()[3];
            }
        }
        ++currentY;
        if (++yMod >= TileHeight) {
            pTileRow += VramWidth;
            yMod = 0;
        }
    }
    else if (
        raster == VSyncRasterCount + BlankingRasterCount + YResolution ||
        raster == VSyncRasterCount + BlankingRasterCount + YResolution + 1
    ) {
        p += HStartPosition;
        for (auto i = 0; i < XResolution * 4; ++i) {
            *p++ = 2;
        }
    }
}

inline uint32_t InterruptBit(int channel)
{
    return 1u << channel; 
}

static void Handler()
{
    extern uint8_t TimerCount;

    volatile auto status = dma_hw->ints0;
    dma_hw->ints0 = status; // Clear IRQ

    for (auto i = 0; i < DmaChannelCount; ++i) {
        if ((status & InterruptBit(dmaChannels[i])) != 0) {
            MakeDmaBuffer(dmaBuffer[i], currentRaster);
		    dma_channel_set_read_addr(dmaChannels[i], dmaBuffer[i], false);
        }
    }
    if (++currentRaster == RasterCount) {
        currentRaster = 0;
        ++TimerCount;
        SoundHandler();
    }
}

static void InitializePwmDma()
{
    gpio_set_function(Config::Gpio::Video, GPIO_FUNC_PWM);
    auto pwmSlice = pwm_gpio_to_slice_num(Config::Gpio::Video);

    auto pwmConfig = pwm_get_default_config();
    pwm_config_set_clkdiv(&pwmConfig, 1);

    pwm_init(pwmSlice, &pwmConfig, true);
    pwm_set_wrap(pwmSlice, PwmCycle - 1);

    auto pOut = reinterpret_cast<io_rw_16 *>(&pwm_hw->slice[pwmSlice].cc) + 1;
    for (auto i = 0; i < DmaChannelCount; ++i)
    {
        dmaChannels[i] = dma_claim_unused_channel(true);
    }
    uint32_t mask = 0;
    for (auto i = 0; i < DmaChannelCount; ++i)
    {
        auto dmaChannelConfig = dma_channel_get_default_config(dmaChannels[i]);
        channel_config_set_transfer_data_size(&dmaChannelConfig, DMA_SIZE_16);
        channel_config_set_read_increment(&dmaChannelConfig, true);
        channel_config_set_write_increment(&dmaChannelConfig, false);
        channel_config_set_dreq(&dmaChannelConfig, DREQ_PWM_WRAP0 + pwmSlice);
        auto nextChannel = dmaChannels[(i + 1) % DmaChannelCount];
        channel_config_set_chain_to(&dmaChannelConfig, nextChannel);
        dma_channel_configure(
            dmaChannels[i],
            &dmaChannelConfig,
            pOut,
            dmaBuffer[i],
            SamplesPerRaster,
            false);
        memset(dmaBuffer[i], SamplesPerRaster * sizeof(uint16_t), 0);
        MakeDmaBuffer(dmaBuffer[i], i);
        mask |= InterruptBit(dmaChannels[i]);
    }
    dma_set_irq0_channel_mask_enabled(mask ,true);
	irq_set_exclusive_handler(DMA_IRQ_0, Handler);
	irq_set_enabled(DMA_IRQ_0, true);
    currentRaster = 0;
	dma_channel_start(dmaChannels[0]);
}

void InitNtsc()
{
    for (auto& sprite : SpriteAttributes) {
        sprite.y = YResolution;
    }
    set_sys_clock_khz(Config::SystemClock, true);
    InitializePwmDma();
}

void InitializeColors(const uint8_t* pPaletteValues)
{
    auto pSource = pPaletteValues;
    for (auto i = 0; i < ColorCount; ++i) {
        auto r = *pSource++;
        auto g = *pSource++;
        auto b = *pSource++;
		colors[i].SetRgb(r, g, b);
	}
}



void ShowSprite(uint8_t index, uint8_t x, uint8_t y, uint8_t pattern)
{
    auto& sprite = SpriteAttributes[index];
    sprite.x = x;
    sprite.y = y;
    sprite.pattern = pattern;
}
