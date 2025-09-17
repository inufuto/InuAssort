#include "Stage.h"
#include "MovingEnemy.h"
#include "Direction.h"
#include "Sprite.h"

namespace guntus {

constexpr byte MaxMemberCount = MaxEnemyCount;

struct Team {
    byte memberCount;
    constptr<Formation> pFormation;
    constptr<Course> pCourse;
    byte nextMember;
    ptr<MovingEnemy> members[MaxMemberCount];
    byte sallyCount;
    byte directionIndex;
    byte courceElementIndex;
    constptr<CourseElement> pCourseElement;
    byte directions[MaxMemberCount * 2];
};

extern Team Teams[];

extern constptr<Formation> pFormation;
extern byte FormationCount;

extern void InitTeams();
extern void StartTeam();
extern void MoveTeams();
extern void RemoveMember(ptr<MovingEnemy> pEnemy);

}