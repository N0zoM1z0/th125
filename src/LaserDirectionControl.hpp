#pragma once
#include "LaserRibbonVector.hpp"
#include "StageTween.hpp"
#include "BulletSoundQueue.hpp"

namespace laser_direction_detail
{
template <unsigned int SoundOffset>
struct DirectionControlView
{
    unsigned char unknown000[0x5c];
    LaserRibbonVectorView velocity;
    float angle;
    unsigned char unknown06c[8];
    float speed;
    unsigned char unknown078[0x120 - 0x78];
    StageTimerView time;
    float resetSpeed, angleStep;
    unsigned char unknown13c[0xc];
    int duration, repeat, completed;
    unsigned char unknown154[0x430 - 0x154];
    unsigned int actions;
    unsigned char unknown434[SoundOffset - 0x434];
    int transformSound;
};
typedef char DirectionTimeOffset[(offsetof(DirectionControlView<0x638>,time)==0x120)?1:-1];
typedef char DirectionRepeatOffset[(offsetof(DirectionControlView<0x638>,repeat)==0x14c)?1:-1];
typedef char LineDirectionSoundOffset[(offsetof(DirectionControlView<0x638>,transformSound)==0x638)?1:-1];
typedef char CurveDirectionSoundOffset[(offsetof(DirectionControlView<0x630>,transformSound)==0x630)?1:-1];

__forceinline void ResetDirectionTime(StageTimerView &time)
{
    if (!(time.flags & 1))
    {
        time.fraction = 0.0f;
        time.current = 0;
        time.previous = -999999;
        time.scale = &g_AnimationTimeScale;
        time.flags |= 1;
    }
    time.fraction = 0.0f;
    time.current = 0;
    time.previous = -1;
}

// Each interval tapers velocity to zero. At the boundary, rotate and
// restore the configured speed; report completion after the final turn.
template <unsigned int SoundOffset>
__forceinline int DecelerateAndTurn(void *laser)
{
    DirectionControlView<SoundOffset> &control = *reinterpret_cast<DirectionControlView<SoundOffset> *>(laser);
    int duration = control.duration;
    float magnitude;
    if (control.time.current >= duration)
    {
        if (control.transformSound >= 0)
            g_BulletSoundPlayer.Play(control.transformSound);
        ++control.completed;
        control.angle += control.angleStep;
        magnitude = control.speed = control.resetSpeed;
        ResetDirectionTime(control.time);
        if (control.completed >= control.repeat)
        {
            control.velocity.FromAngleMagnitude(control.angle, magnitude);
            control.actions &= ~0x10u;
            return 1;
        }
    }
    else
        magnitude = control.speed - control.speed * control.time.fraction / duration;
    control.velocity.FromAngleMagnitude(control.angle, magnitude);
    AdvanceStageTimer(&control.time);
    return 0;
}
}
