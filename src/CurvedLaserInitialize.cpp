#include "CurvedLaserInitialize.hpp"
#include "CurvedLaserMotion.hpp"
#include "LaserManagerLifecycle.hpp"
#include "AnimationRuntime.hpp"
#include "AnimationQuad.hpp"
#include "BulletSoundQueue.hpp"
#include "AngleMath.hpp"
#include <new>
#include <stdlib.h>

void __stdcall WriteLaserRibbonPolar(CameraVector *position, float angle, float magnitude);

namespace
{
struct CurveMotionInitializationView
{
    unsigned char unknown000[0xc];
    int state, kind;
    unsigned char unknown014[0x50 - 0x14];
    CameraVector origin, velocity;
    float angle;
    unsigned char unknown06c[4];
    float width, speed;
    unsigned char unknown078[0x42c - 0x78];
    int actionMarker;
    unsigned char unknown430[0x450 - 0x430];
    short scriptType, color;
};

struct CurveInitializationConfigView
{
    CameraVector origin;
    float angle, width, speed;
    short type, color;
    int pointCount;
    float originOffset;
};
struct CurveInitializationVmView
{
    unsigned char unknown000[0x4a4];
    unsigned char textWidth, textHeight;
    unsigned char unknown4a6[0x4b4 - 0x4a6];
    int (__fastcall *scriptForColor)(CreatedAnimationVmView *);
    CurvedLaserCaptureView *laser;
};

typedef char CurveMotionWidthOffset[(offsetof(CurveMotionInitializationView, width) == 0x70) ? 1 : -1];
typedef char CurveMotionActionMarkerOffset[(offsetof(CurveMotionInitializationView, actionMarker) == 0x42c) ? 1 : -1];
typedef char CurveMotionColorOffset[(offsetof(CurveMotionInitializationView, color) == 0x452) ? 1 : -1];
typedef char CurveInitConfigOffset[(offsetof(CurveInitializationConfigView, originOffset) == 0x20) ? 1 : -1];
typedef char CurveInitVmHookOffset[(offsetof(CurveInitializationVmView, scriptForColor) == 0x4b4) ? 1 : -1];

static __forceinline CurveMotionInitializationView &Motion(CurvedLaserCaptureView *laser)
{
    return *reinterpret_cast<CurveMotionInitializationView *>(&laser->base);
}
static __forceinline CurveInitializationVmView &Hooks(CreatedAnimationVmView &vm)
{
    return *reinterpret_cast<CurveInitializationVmView *>(&vm);
}
static __forceinline void InterruptAndTick(CreatedAnimationVmView &vm)
{
    AnimationVmView &animation = *reinterpret_cast<AnimationVmView *>(&vm);
    if (animation.interruptCallback)
        animation.interruptCallback(&animation, 2);
    animation.pendingInterrupt = 2;
    animation.Advance();
}
static __forceinline void SetLaserTime(StageTimerView &timer, float frame)
{
    if (!(timer.flags & 1))
    {
        timer.fraction = 0.0f;
        timer.current = 0;
        timer.previous = -999999;
        timer.scale = &g_AnimationTimeScale;
        timer.flags |= 1;
    }
    int current = static_cast<int>(frame);
    timer.fraction = frame;
    timer.current = current;
    timer.previous = static_cast<int>(static_cast<unsigned int>(current) - 1);
}

static __forceinline void CopyAction(CurvedLaserActionRecord &destination,
    const CurvedLaserActionRecord &source)
{
    destination.next = source.next;
    destination.unknown004 = source.unknown004;
    destination.startFrame = source.startFrame;
    destination.endFrame = source.endFrame;
    destination.flags = source.flags;
    destination.direction = source.direction;
    destination.origin = source.origin;
    destination.angle = source.angle;
    destination.speed = source.speed;
    destination.unknown034 = source.unknown034;
    destination.unknown038 = source.unknown038;
}
}

int __fastcall CurvedLaserColorScript(CreatedAnimationVmView *vm)
{
    return Motion(Hooks(*vm).laser).color + 0x1f0;
}

int CurvedLaserInitializationView::Initialize(const CurvedLaserConfigView *config)
{
    CurvedLaserCaptureView *laser = this;
    laser->config = *config;
    CurveInitializationConfigView &shape =
        *reinterpret_cast<CurveInitializationConfigView *>(&laser->config);
    CurveMotionInitializationView &motion = Motion(laser);
    motion.state = 2;
    motion.kind = 2;
    motion.scriptType = shape.type;
    motion.color = shape.color;

    ResetCreatedAnimationVm(&laser->body);
    Hooks(laser->body).scriptForColor = CurvedLaserColorScript;
    Hooks(laser->body).laser = laser;
    InitializeBulletAnimation(&laser->body, g_PlayerCameraLaserScore->document,
        motion.scriptType + 0x103);
    InterruptAndTick(laser->body);
    laser->body.flags = (laser->body.flags & ~0xc0u) | 0x20;
    laser->body.flags = (laser->body.flags & 0xe18fffff) | 0x1800000;

    AnimationDocumentView *document = g_PlayerCameraLaserScore->document;
    int headScript = shape.color + 0x36;
    ResetCreatedAnimationVm(&laser->head);
    Hooks(laser->head).textHeight = 16;
    Hooks(laser->head).textWidth = 16;
    InitializeDocumentAnimation(&laser->head, document, headScript);
    InterruptAndTick(laser->head);
    laser->head.flags = (laser->head.flags & ~0xc0u) | 0x20;
    laser->head.flags = (laser->head.flags & 0xe1ffffff) | 0x1000000;

    laser->vertices = malloc(static_cast<size_t>(shape.pointCount) * 2 * sizeof(DebugTextVertexView));
    laser->points = static_cast<CurvedLaserCapturePointView *>(
        malloc(static_cast<size_t>(shape.pointCount) * sizeof(CurvedLaserPointMotionView)));

    motion.origin = shape.origin;
    if (shape.originOffset != 0.0f)
    {
        CameraVector offset;
        WriteLaserRibbonPolar(&offset, shape.angle, shape.originOffset);
        motion.origin.x += offset.x;
        motion.origin.y += offset.y;
        shape.origin.x = motion.origin.x;
        shape.originOffset = 0.0f;
        shape.origin.y = motion.origin.y;
        shape.origin.z = motion.origin.z;
    }
    motion.width = shape.width;
    motion.angle = shape.angle;
    motion.speed = shape.speed;
    WriteLaserRibbonPolar(&motion.velocity, shape.angle, shape.speed);
    motion.velocity.z = 0.0f;

    for (int i = 0; i < shape.pointCount; ++i)
    {
        CurvedLaserPointMotionView &point = reinterpret_cast<CurvedLaserPointMotionView *>(laser->points)[i];
        point.position.x = motion.origin.x;
        point.position.y = motion.origin.y;
        point.position.z = motion.origin.z;
        point.direction = g_BulletTweenZero;
        point.angle = shape.angle;
        point.speed = shape.speed;
    }
    SetLaserTime(laser->base.age, laser->config.startFrame);

    CurvedLaserActionRecord &action = *reinterpret_cast<CurvedLaserActionRecord *>(&laser->actions);
    if (laser->config.actions)
    {
        CurvedLaserActionRecord *source =
            reinterpret_cast<CurvedLaserActionRecord *>(laser->config.actions);
        CopyAction(action, *source);
        CurvedLaserActionRecord *destination = &action;
        for (; source; source = source->next)
        {
            if (source->next)
            {
                destination->next = static_cast<CurvedLaserActionRecord *>(::operator new(sizeof(action)));
                CopyAction(*destination->next, *source->next);
                destination = destination->next;
            }
        }
        laser->config.actions = 0;
        motion.actionMarker = 99;
    }
    else
    {
        action.next = 0;
        action.speed = motion.speed;
        action.angle = NormalizeAngle(motion.angle);
        WriteLaserRibbonPolar(&action.direction, motion.angle, 1.0f);
        action.direction.z = 0.0f;
        action.startFrame = 0.0f;
        action.origin.x = motion.origin.x;
        action.endFrame = 999999.0f;
        action.origin.y = motion.origin.y;
        action.flags = 0;
        action.origin.z = motion.origin.z;
    }
    CurvedLaserPointMotionView *points = reinterpret_cast<CurvedLaserPointMotionView *>(laser->points);
    points->direction.x = motion.velocity.x;
    points->direction.y = motion.velocity.y;
    points->direction.z = motion.velocity.z;

    for (int i = 0; i < shape.pointCount; ++i)
    {
        CurvedLaserPointMotionView *point = reinterpret_cast<CurvedLaserPointMotionView *>(laser->points) + i;
        const CurvedLaserPointMotionView *previous = point - 1;
        float frame = laser->base.age.fraction - i;
        EvaluateCurvedLaserPoint(&action, &point->angle, &point->speed, point, previous,
            previous->speed, previous->angle, frame, i);
    }

    SetLaserTime(laser->base.timer438, 30.0f);
    if (laser->config.sound >= 0)
        PlayPositionedBulletSound(laser->config.sound, 0.0f);
    SetLaserTime(laser->base.timer028, 0.0f);
    return 0;
}
