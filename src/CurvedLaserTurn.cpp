#include "CurvedLaserTurn.hpp"
#include "AngleMath.hpp"
#include "LaserRibbonVector.hpp"
#include "StageTween.hpp"

namespace
{
struct LaserTurnState
{
    unsigned char unknown000[0x5c];
    LaserRibbonVectorView velocity;
    float angle;
    unsigned char unknown06c[8];
    float speed;
    unsigned char unknown078[0xec - 0x78];
    StageTimerView time;
    float speedDelta, angleDelta;
    unsigned char unknown108[0xc];
    int duration;
    unsigned char unknown118[0x430 - 0x118];
    unsigned int actions;
};
typedef char TurnTimerOffset[(offsetof(LaserTurnState, time) == 0xec) ? 1 : -1];
typedef char TurnDurationOffset[(offsetof(LaserTurnState, duration) == 0x114) ? 1 : -1];
typedef char TurnActionsOffset[(offsetof(LaserTurnState, actions) == 0x430) ? 1 : -1];
}

int CurvedLaserTurnView::TurnAndAccelerate()
{
    LaserTurnState &motion = *reinterpret_cast<LaserTurnState *>(this);
    if (motion.time.current >= motion.duration)
    {
        motion.actions &= ~8u;
        return 1;
    }
    motion.angle = AddAngles(motion.angle, motion.angleDelta * g_AnimationTimeScale);
    motion.speed = motion.speedDelta * g_AnimationTimeScale + motion.speed;
    motion.velocity.FromAngleMagnitude(motion.angle, motion.speed);
    AdvanceStageTimer(&motion.time);
    return 0;
}
