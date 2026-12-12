#include "LineLaserUpdate.hpp"
#include "LaserPlayerContact.hpp"
#include "LaserPlayfield.hpp"
#include "LaserRibbonVector.hpp"
#include "PlayerLifecycle.hpp"
#include "StageTween.hpp"
#include "StageTimerAdd.hpp"
#include "AnimationRuntime.hpp"

namespace
{
struct LineUpdateVtable
{
    void (__thiscall *prepare)(LineLaserUpdateView *);
    void *unknown004[5];
    int (__thiscall *capture)(LineLaserUpdateView *, const CameraVector *,
        const CameraVector *, float, int, int);
    void *unknown01c[4];
    int (__thiscall *control[9])(LineLaserUpdateView *);
};

struct LineUpdateMotion
{
    const LineUpdateVtable *vtable;
    unsigned char unknown004[0x50 - 4];
    CameraVector origin, velocity;
    float angle, length, width, speed, travel;
    unsigned char unknown07c[0x188 - 0x7c];
    StageTimerView wait;
    unsigned char unknown19c[0x430 - 0x19c];
    unsigned int actions;
    unsigned char unknown434[0x44c - 0x434];
    int protection;
};

struct LineUpdateSettings
{
    CameraVector origin;
    float angle, lengthCap, initialLength, travelCap;
    unsigned char unknown01c[0x1e8 - 0x1c];
};

typedef char LineUpdateTravelOffset[(offsetof(LineUpdateMotion, travel) == 0x78) ? 1 : -1];
typedef char LineUpdateActionsOffset[(offsetof(LineUpdateMotion, actions) == 0x430) ? 1 : -1];
typedef char LineUpdateControlOffset[(offsetof(LineUpdateVtable, control) == 0x2c) ? 1 : -1];
typedef char LineUpdateCaptureOffset[(offsetof(LineUpdateVtable, capture) == 0x18) ? 1 : -1];
typedef char LineUpdateWaitOffset[(offsetof(LineUpdateMotion, wait) == 0x188) ? 1 : -1];
typedef char LineUpdateTravelCapOffset[(offsetof(LineUpdateSettings, travelCap) == 0x18) ? 1 : -1];

__forceinline void DecrementLineWait(StageTimerView &timer, double frames)
{
    timer.previous = timer.current;
    if (*timer.scale > static_cast<double>(0.99f) && *timer.scale < 1.01f)
        timer.fraction = static_cast<float>(timer.fraction - frames);
    else
    {
        float delta = static_cast<float>(*timer.scale * frames);
        timer.fraction -= delta;
    }
    timer.current = static_cast<int>(timer.fraction);
}

__forceinline void SetLineScale(float &component, unsigned int &flags,
    const float &value, const float &divisor)
{
    double ratio = static_cast<double>(value) / divisor;
    flags |= 8;
    component = static_cast<float>(ratio);
}

__forceinline void MoveLineOrigin(CameraVector &origin, const CameraVector &step)
{
    origin.x += step.x;
    origin.y += step.y;
    origin.z = step.z + origin.z;
}

__forceinline void OffsetLinePoint(CameraVector &point, const CameraVector &origin)
{
    point.x = origin.x + point.x;
    point.y = origin.y + point.y;
    point.z = origin.z + point.z;
}
}

// Drain completed actions before moving the line. The same frame may
// activate a subsequent action, so re-run the virtual command dispatcher
// while one or more controls report completion.
int LineLaserUpdateView::Update()
{
    LineUpdateMotion &motion = *reinterpret_cast<LineUpdateMotion *>(&base);
    LineUpdateSettings &settings = *reinterpret_cast<LineUpdateSettings *>(&config);
    int completed;
    do
    {
        motion.vtable->prepare(this);
        if (!motion.actions) break;
        completed = 0;
        if (motion.actions & 1) completed = motion.vtable->control[0](this);
        if (motion.actions & 4) completed += motion.vtable->control[1](this);
        if (motion.actions & 8) completed += motion.vtable->control[2](this);
        if (motion.actions & 0x10) completed += motion.vtable->control[3](this);
        if (motion.actions & 0x40) completed += motion.vtable->control[4](this);
        if (motion.actions & 0x20) completed += motion.vtable->control[5](this);
        if (motion.actions & 0x100) completed += motion.vtable->control[6](this);
        if (motion.actions & 0x20000) completed += motion.vtable->control[7](this);
        if (motion.actions & 0x40000) completed += motion.vtable->control[8](this);
        if (motion.actions & 0x1000)
        {
            if (motion.wait.current <= 0)
            {
                motion.actions ^= 0x1000;
                ++completed;
            }
            else
                DecrementLineWait(motion.wait, 1.0);
        }
        if (motion.protection)
            --motion.protection;
    } while (completed != 0);

    // The polar helper fills only X/Y. Z is not consumed by the playfield
    // and player-contact rectangle tests; initialize it for defined C++.
    LaserRibbonVectorView point;
    if (motion.length < settings.lengthCap)
    {
        point.z = 0.0f;
        motion.length += motion.speed * g_AnimationTimeScale;
        if (settings.lengthCap < motion.length)
            motion.length = settings.lengthCap;
    }
    else
    {
        motion.travel += motion.speed * g_AnimationTimeScale;
        point.x = motion.velocity.x * g_AnimationTimeScale;
        point.y = motion.velocity.y * g_AnimationTimeScale;
        point.z = g_AnimationTimeScale * motion.velocity.z;
        MoveLineOrigin(motion.origin, point);
        if (settings.travelCap > 0.0f &&
            motion.travel + motion.length > settings.travelCap)
        {
            float length = settings.travelCap - motion.travel;
            motion.length = length;
            settings.lengthCap = length;
            if (motion.length <= 0.0f)
                return 1;
        }
    }

    if (base.timer438.current <= 0)
    {
        point.FromAngleMagnitude(motion.angle, motion.length);
        OffsetLinePoint(point, motion.origin);
        if (reinterpret_cast<LaserCapturePosition &>(motion.origin).OutsidePlayfield(motion.width, motion.width) &&
            reinterpret_cast<LaserCapturePosition &>(point).OutsidePlayfield(motion.width, motion.width))
            return 1;
    }
    else
        AddStageTimer(&base.timer438, -1.0f);

    if (motion.length > 16.0f && motion.width > 3.0f)
    {
        point.FromAngleMagnitude(motion.angle, static_cast<float>(motion.length / 10.0));
        point.x = motion.origin.x + point.x;
        point.y = motion.origin.y + point.y;
        point.z = motion.origin.z + point.z;
        double width;
        if (motion.width < 32.0f)
            width = motion.width * 0.5;
        else
            width = motion.width - (16.0 + motion.width) * 0.5;
        int collision = ClassifyLaserPlayerContact(&point, motion.angle,
            static_cast<float>(width), static_cast<float>(motion.length * 4.0 / 5.0));
        if (collision == 1)
        {
            int (__thiscall *capture)(LineLaserUpdateView *, const CameraVector *,
                const CameraVector *, float, int, int) = motion.vtable->capture;
            CameraVector extent;
            extent.x = 32.0f;
            extent.y = 32.0f;
            extent.z = 0.0f;
            capture(this, &g_PlayerSystem->position, &extent, 0.0f, 0, collision);
        }
        else if (collision == 2)
            AdvanceStageTimer(&base.timer028);
    }

    CreatedAnimationVmView *vm = &body;
    SetLineScale(vm->scale040[0], vm->flags, motion.width, body.sprite->width);
    SetLineScale(vm->scale040[1], vm->flags, motion.length, body.sprite->height);
    reinterpret_cast<AnimationVmView *>(vm)->Advance();
    if (motion.travel == 0.0f)
        reinterpret_cast<AnimationVmView *>(&head)->Advance();
    AdvanceStageTimer(&base.age);
    return 0;
}
