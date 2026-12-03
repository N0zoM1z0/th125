#include "CurvedLaserUpdate.hpp"
#include "CurvedLaserMotion.hpp"
#include "AnimationRuntime.hpp"
#include "PlayerLifecycle.hpp"

void __stdcall WriteLaserRibbonPolar(CameraVector *position, float angle, float magnitude);
int __stdcall ClassifyLaserPlayerContact(const CameraVector *center, float angle, float width, float length);

namespace
{
typedef int (__thiscall *LaserUpdateAction)(CurvedLaserUpdateView *);
struct CurveUpdateVtableView
{
    void (__thiscall *prepare)(CurvedLaserUpdateView *);
    void *slots1To5[5];
    int (__thiscall *capture)(CurvedLaserUpdateView *, const CameraVector *, const CameraVector *, float, int, int);
    void *slots7To10[4];
    LaserUpdateAction action1, action4, action8, action10, action40, action20;
    LaserUpdateAction action100, action20000, action40000;
    void *slot20;
    LaserUpdateAction action400;
};
struct CurveUpdateStateView
{
    const CurveUpdateVtableView *vtable;
    unsigned char unknown004[0x50 - 4];
    CameraVector origin;
    unsigned char unknown05c[0xc];
    float angle, velocityX, width;
    unsigned char unknown074[0x188 - 0x74];
    StageTimerView actionTimer;
    unsigned char unknown19c[0x430 - 0x19c];
    unsigned int flags;
    unsigned char unknown434[0x18];
    unsigned int actionCooldown;
};
struct CurveUpdateSpawnView
{
    CameraVector position;
    float angle, width, speed;
};
typedef char CurveCaptureSlotOffset[(offsetof(CurveUpdateVtableView, capture) == 0x18) ? 1 : -1];
typedef char CurveUpdateLastActionOffset[(offsetof(CurveUpdateVtableView, action400) == 0x54) ? 1 : -1];
typedef char CurveActionTimerOffset[(offsetof(CurveUpdateStateView, actionTimer) == 0x188) ? 1 : -1];
typedef char CurveUpdateFlagsOffset[(offsetof(CurveUpdateStateView, flags) == 0x430) ? 1 : -1];
typedef char CurveActionCooldownOffset[(offsetof(CurveUpdateStateView, actionCooldown) == 0x44c) ? 1 : -1];

static __forceinline bool IsUnitScale(float scale)
{
    return scale > static_cast<double>(0.99f) && scale < 1.01f;
}
static __forceinline void CountDown(StageTimerView &timer)
{
    timer.previous = timer.current;
    if (IsUnitScale(*timer.scale))
        timer.fraction = static_cast<float>(timer.fraction - 1.0);
    else
    {
        float step = static_cast<float>(*timer.scale * 1.0);
        timer.fraction -= step;
    }
    timer.current = static_cast<int>(timer.fraction);
}
static __forceinline void Tick(StageTimerView &timer)
{
    timer.previous = timer.current;
    if (IsUnitScale(*timer.scale))
    {
        timer.current = static_cast<int>(static_cast<unsigned int>(timer.current) + 1);
        timer.fraction = static_cast<float>(timer.fraction + 1.0);
    }
    else
    {
        timer.fraction = *timer.scale + timer.fraction;
        timer.current = static_cast<int>(timer.fraction);
    }
}
}

int CurvedLaserUpdateView::Update()
{
    CurveUpdateStateView &state = *reinterpret_cast<CurveUpdateStateView *>(&base);
    unsigned int repeat;
    do
    {
        state.vtable->prepare(this);
        if (!state.flags) break;
        repeat = 0;
        if (state.flags & 1) repeat = state.vtable->action1(this);
        if (state.flags & 4) repeat += state.vtable->action4(this);
        if (state.flags & 8) repeat += state.vtable->action8(this);
        if (state.flags & 0x10) repeat += state.vtable->action10(this);
        if (state.flags & 0x40) repeat += state.vtable->action40(this);
        if (state.flags & 0x20) repeat += state.vtable->action20(this);
        if (state.flags & 0x100) repeat += state.vtable->action100(this);
        if (state.flags & 0x20000) repeat += state.vtable->action20000(this);
        if (state.flags & 0x40000) repeat += state.vtable->action40000(this);
        if (state.flags & 0x400) repeat += state.vtable->action400(this);
        if (state.flags & 0x1000)
        {
            if (state.actionTimer.current <= 0)
            {
                state.flags ^= 0x1000;
                ++repeat;
            }
            else CountDown(state.actionTimer);
        }
        if (state.actionCooldown) --state.actionCooldown;
    } while (repeat);

    const CurveUpdateSpawnView &spawn = *reinterpret_cast<const CurveUpdateSpawnView *>(&config);
    CurvedLaserPointMotionView *point = reinterpret_cast<CurvedLaserPointMotionView *>(points);
    int hasPrevious = 0;
    for (int i = 0; i < config.pointCount; ++i, ++point)
    {
        double frame = static_cast<double>(base.age.fraction) - i;
        if (frame >= 0.0)
        {
            const CurvedLaserPointMotionView *previous = hasPrevious ? point - 1 : point;
            EvaluateCurvedLaserPoint(reinterpret_cast<CurvedLaserActionRecord *>(&actions),
                &point->angle, &point->speed, point, previous, previous->speed, previous->angle,
                static_cast<float>(frame), hasPrevious);
            hasPrevious = 1;
        }
        else
        {
            point->position.x = spawn.position.x;
            point->position.y = spawn.position.y;
            point->position.z = spawn.position.z;
            point->direction = g_BulletTweenZero;
            point->angle = spawn.angle;
            point->speed = spawn.speed;
        }
    }

    CameraVector center;
    if (base.timer438.current <= 0 && !(state.flags & 0x400))
    {
        int i = 0;
        point = reinterpret_cast<CurvedLaserPointMotionView *>(points);
        for (; i < config.pointCount; ++i, ++point)
        {
            WriteLaserRibbonPolar(&center, state.angle, state.velocityX);
            center.x = state.origin.x + center.x;
            center.y += state.origin.y;
            center.z = state.origin.z;
            const LaserCapturePosition &position = point->position;
            float marginX = state.width, marginY = state.width;
            if (position.x + marginX <= -192.0 || position.x - marginX >= 192.0 ||
                position.y + marginY <= 0.0 || position.y - marginY >= 448.0)
                continue;
            break;
        }
        if (i >= config.pointCount) return 1;
    }
    else CountDown(base.timer438);

    point = reinterpret_cast<CurvedLaserPointMotionView *>(points);
    float distance = 0.0f;
    for (int i = 0; i < config.pointCount - 1; ++i, ++point)
    {
        WriteLaserRibbonPolar(&center, point->angle, static_cast<float>(point->speed * 0.5));
        center.x = point->position.x + center.x;
        center.y = point->position.y + center.y;
        center.z = point->position.z;
        distance += point->speed;
        if (distance >= 16.0f)
        {
            int contact = ClassifyLaserPlayerContact(&center, point->angle,
                static_cast<float>(state.width * 0.5), point->speed);
            if (contact == 1)
            {
                CameraVector extent = {32.0f, 32.0f, 0.0f};
                state.vtable->capture(this, &g_PlayerSystem->position, &extent, 0.0f, 0, 1);
            }
        }
    }
    reinterpret_cast<AnimationVmView *>(&head)->Advance();
    Tick(base.timer028);
    Tick(base.age);
    return 0;
}
