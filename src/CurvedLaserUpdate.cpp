#include "CurvedLaserUpdate.hpp"
#include "CurvedLaserMotion.hpp"
#include "LaserRibbonVector.hpp"
#include "LaserVirtuals.hpp"
#include "AnimationRuntime.hpp"
#include "PlayerLifecycle.hpp"

int __stdcall ClassifyLaserPlayerContact(const CameraVector *center, float angle, float width, float length);

namespace
{
struct CurveUpdateStateView
{
    unsigned char unknown000[0x50];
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
typedef char CurveActionTimerOffset[(offsetof(CurveUpdateStateView, actionTimer) == 0x188) ? 1 : -1];
typedef char CurveUpdateFlagsOffset[(offsetof(CurveUpdateStateView, flags) == 0x430) ? 1 : -1];
typedef char CurveActionCooldownOffset[(offsetof(CurveUpdateStateView, actionCooldown) == 0x44c) ? 1 : -1];

static __forceinline bool IsUnitScale(const float &scale)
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
    LaserVirtuals *virtuals = reinterpret_cast<LaserVirtuals *>(this);
    unsigned int repeat;
    do
    {
        virtuals->Prepare();
        if (!state.flags) break;
        repeat = 0;
        if (state.flags & 1) repeat = virtuals->Control0();
        if (state.flags & 4) repeat += virtuals->Control1();
        if (state.flags & 8) repeat += virtuals->Control2();
        if (state.flags & 0x10) repeat += virtuals->Control3();
        if (state.flags & 0x40) repeat += virtuals->Control4();
        if (state.flags & 0x20) repeat += virtuals->Control5();
        if (state.flags & 0x100) repeat += virtuals->Control6();
        if (state.flags & 0x20000) repeat += virtuals->Control7();
        if (state.flags & 0x40000) repeat += virtuals->Control8();
        if (state.flags & 0x400) repeat += virtuals->Control9();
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
        float frame = base.age.fraction - i;
        if (frame >= 0.0f)
        {
            const CurvedLaserPointMotionView *previous = point - 1;
            EvaluateCurvedLaserPoint(reinterpret_cast<CurvedLaserActionRecord *>(&actions),
                &point->angle, &point->speed, point, previous, previous->speed, previous->angle,
                frame, hasPrevious);
            hasPrevious = 1;
        }
        else
        {
            static_cast<BulletVectorView &>(point->position) =
                reinterpret_cast<const BulletVectorView &>(spawn.position);
            point->direction = g_BulletTweenZero;
            point->angle = spawn.angle;
            point->speed = spawn.speed;
        }
    }

    LaserRibbonVectorView center;
    if (base.timer438.current <= 0 && !(state.flags & 0x400))
    {
        int i = 0;
        point = reinterpret_cast<CurvedLaserPointMotionView *>(points);
        for (; i < config.pointCount; ++i, ++point)
        {
            center.FromAngleMagnitude(state.angle, state.velocityX);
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
    // Grazing only latches this flag: nothing reads it after the loop.
    int grazed = 0;
    for (int i = 0; i < config.pointCount - 1; ++i, ++point)
    {
        center.FromAngleMagnitude(point->angle, static_cast<float>(point->speed * 0.5));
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
                CameraVector extent;
                extent.x = 32.0f;
                extent.y = 32.0f;
                extent.z = 0.0f;
                virtuals->Capture(&g_PlayerSystem->position, &extent, 0.0f, 0, 1);
            }
            else if (contact == 2 && !grazed && base.timer028.current % 3 == 0)
                grazed = 1;
        }
    }
    reinterpret_cast<AnimationVmView *>(&head)->Advance();
    Tick(base.timer028);
    Tick(base.age);
    return 0;
}
