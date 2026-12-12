#include "InfiniteLaserUpdate.hpp"
#include "PlayerCameraUpdate.hpp"
#include "StageTimerAdd.hpp"
#include "StageTween.hpp"
#include "AngleMath.hpp"
#include "AnimationRuntime.hpp"

#include "LaserPlayerContact.hpp"

namespace
{
struct InfiniteUpdateVtable
{
    void (__thiscall *prepare)(InfiniteLaserUpdateView *);
    void *unknown004[5];
    int (__thiscall *capture)(InfiniteLaserUpdateView *, const CameraVector *,
        const CameraVector *, float, int, int);
};
struct InfiniteUpdateState
{
    const InfiniteUpdateVtable *vtable;
    unsigned char unknown004[8];
    int state;
    unsigned char unknown010[4];
    StageTimerView time;
    unsigned char unknown028[0x50 - 0x28];
    CameraVector origin;
    unsigned char unknown05c[12];
    float angle, length, width, speed, growth;
    unsigned char unknown07c[0x188 - 0x7c];
    StageTimerView waitTime;
    unsigned char unknown19c[0x430 - 0x19c];
    unsigned int activeActions;
    unsigned char unknown434[0x44c - 0x434];
    int protection;
};
struct InfiniteUpdateConfig
{
    CameraVector origin, velocity;
    float angle, angularVelocity, lengthCap, initialLength, width, speed;
    int delayFrames, growFrames, activeFrames, fadeFrames, sound;
    unsigned char unknown044[0x54 - 0x44];
    unsigned int flags;
};
typedef char InfiniteUpdateTimerOffset[(offsetof(InfiniteUpdateState, time) == 0x14) ? 1 : -1];
typedef char InfiniteUpdateWaitOffset[(offsetof(InfiniteUpdateState, waitTime) == 0x188) ? 1 : -1];
typedef char InfiniteUpdateActionsOffset[(offsetof(InfiniteUpdateState, activeActions) == 0x430) ? 1 : -1];
typedef char InfiniteUpdateFlagsOffset[(offsetof(InfiniteUpdateConfig, flags) == 0x54) ? 1 : -1];
typedef char InfiniteUpdateFadeOffset[(offsetof(InfiniteUpdateConfig, fadeFrames) == 0x3c) ? 1 : -1];

__forceinline void AddPosition(CameraVector &position, const CameraVector &step)
{
    position.x = position.x + step.x;
    position.y = position.y + step.y;
    position.z = position.z + step.z;
}

__forceinline void SetInfiniteScale(float &component, unsigned int &flags,
    const float &value, const float &spriteSize)
{
    double ratio = static_cast<double>(value) / spriteSize;
    flags |= 8;
    component = static_cast<float>(ratio);
}
}

// Delay, growth, active and fade are separate phases; growth and active
// completion fall through so the next phase starts on the same tick.
int InfiniteLaserUpdateView::Update()
{
    InfiniteUpdateState &motion = *reinterpret_cast<InfiniteUpdateState *>(&base);
    const InfiniteUpdateConfig &settings = *reinterpret_cast<const InfiniteUpdateConfig *>(&config);
    motion.vtable->prepare(this);
    if (motion.activeActions)
    {
        if (motion.activeActions & 0x1000)
        {
            if (motion.waitTime.current <= 0)
                motion.activeActions ^= 0x1000;
            else
                AddStageTimer(&motion.waitTime, -1.0f);
        }
        if (motion.protection)
            --motion.protection;
    }

    if (motion.length < settings.lengthCap)
    {
        motion.length += motion.speed * g_AnimationTimeScale;
        if (settings.lengthCap < motion.length)
            motion.length = settings.lengthCap;
    }
    float angleStep = settings.angularVelocity * g_AnimationTimeScale;
    motion.angle = AddAngles(motion.angle, angleStep);
    if ((settings.flags & 1) && g_PlayerCameraEnemies->target)
        motion.origin = g_PlayerCameraEnemies->target->position;

    CameraVector scratch;
    scratch.x = g_AnimationTimeScale * settings.velocity.x;
    scratch.y = settings.velocity.y * g_AnimationTimeScale;
    scratch.z = g_AnimationTimeScale * settings.velocity.z;
    AddPosition(motion.origin, scratch);

    switch (motion.state)
    {
    case 3:
        if (motion.time.current >= settings.delayFrames)
        {
            SetStageTimer(&motion.time, 0);
            motion.state = 4;
        }
        break;
    case 4:
        if (motion.time.current >= settings.growFrames)
        {
            SetStageTimer(&motion.time, 0);
            motion.width = settings.width;
            motion.state = 2;
        }
        else
        {
            motion.width = settings.width * motion.time.fraction / settings.growFrames;
            break;
        }
    case 2:
        if (motion.time.current < settings.activeFrames)
            break;
        SetStageTimer(&motion.time, 0);
        motion.state = 5;
    case 5:
        if (motion.time.current >= settings.fadeFrames)
            return 1;
        motion.width = settings.width - motion.time.fraction * settings.width / settings.fadeFrames;
        break;
    }

    if ((motion.state == 4 || motion.state == 2) && motion.length > 16.0f)
    {
        scratch = motion.origin;
        double width;
        if (motion.width < 32.0f)
            width = motion.width * 0.5;
        else
            width = motion.width - (16.0 + motion.width) / 3.0;
        if (ClassifyLaserPlayerContact(&scratch, motion.angle, static_cast<float>(width), motion.length) == 1)
        {
            scratch.x = 32.0f;
            scratch.y = 32.0f;
            scratch.z = 0.0f;
            motion.vtable->capture(this, &g_PlayerSystem->position, &scratch, 0.0f, 0, 1);
        }
    }

    CreatedAnimationVmView *vm = &body;
    SetInfiniteScale(vm->scale040[0], vm->flags, motion.width, body.sprite->width);
    SetInfiniteScale(vm->scale040[1], vm->flags, motion.length, body.sprite->height);
    reinterpret_cast<AnimationVmView *>(vm)->Advance();
    if (motion.growth == 0.0f)
        reinterpret_cast<AnimationVmView *>(&head)->Advance();
    return 0;
}
