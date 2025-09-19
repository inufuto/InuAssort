# Generated Cmake Pico project file

cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Initialise pico_sdk from installed location
# (note this can come from environment, CMake cache etc)

# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.2.0)
set(toolchainVersion 14_2_Rel1)
set(picotoolVersion 2.2.0)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
set(PICO_BOARD pico CACHE STRING "Board type")

# Pull in Raspberry Pi Pico SDK (must be before project)
include(pico_sdk_import.cmake)

project(assort C CXX ASM)

# Initialise the Raspberry Pi Pico SDK
pico_sdk_init()

add_executable(assort 
    assort.cpp
    #
    Ntsc.cpp Color.cpp Sound.cpp ScanKeys.cpp Timer.cpp Sound.cpp Sprite.cpp
    Menu.cpp Math.cpp
)
add_subdirectory(cracky)
add_subdirectory(antiair)
add_subdirectory(neuras)
add_subdirectory(mieyen)
add_subdirectory(lift)
add_subdirectory(cacorm)
add_subdirectory(svellas)
add_subdirectory(bootskell)
add_subdirectory(yewdow)
add_subdirectory(hopman)
add_subdirectory(battlot)
add_subdirectory(ascend)
add_subdirectory(mazy2)
add_subdirectory(osotos)
add_subdirectory(cavit)
add_subdirectory(guntus)
add_subdirectory(aerial)
add_subdirectory(ruptus)
add_subdirectory(impetus)
add_subdirectory(mazy)

pico_set_program_name(assort "assort")
pico_set_program_version(assort "1.0")

# Modify the below lines to enable/disable output over UART/USB
pico_enable_stdio_uart(assort 0)
pico_enable_stdio_usb(assort 0)

# Add the standard library to the build
target_link_libraries(assort
    pico_stdlib
    hardware_pwm
    hardware_dma
    tinyusb_host
    tinyusb_board
)

# Add the standard include files to the build
target_include_directories(assort PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}
    ${PICO_SDK_PATH}/lib/tinyusb/src
    ${PICO_SDK_PATH}/lib/tinyusb/src/class/hid
    ${PICO_SDK_PATH}/lib/tinyusb/src/portable/raspberrypi/rp2040
)

pico_add_extra_outputs(assort)

