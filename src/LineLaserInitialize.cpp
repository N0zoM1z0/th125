#include "LineLaserInitialize.hpp"
#include "LaserManagerLifecycle.hpp"
#include "LaserRibbonVector.hpp"
#include "AnimationRuntime.hpp"
#include "BulletSoundQueue.hpp"

namespace
{
struct LineLaserMotionView
{
    unsigned char unknown000[0xc];
    int state, kind;
    unsigned char unknown014[0x50 - 0x14];
    CameraVector origin;
    LaserRibbonVectorView velocity;
    float angle, length, width, speed, growth;
    unsigned char unknown07c[0x450 - 0x7c];
    short type, color;
};
struct LineLaserShapeView
{
    CameraVector origin;
    float angle, initialLength, length;
    unsigned char unknown018[4];
    float width, speed;
    short type, color;
    float originOffset;
    unsigned char unknown02c[0x1e0 - 0x2c];
    int spawnSound;
    int reflectionSound;
};
struct LineLaserVmHooks
{
    unsigned char unknown000[0x4a4];
    unsigned char textHeight, textWidth;
    unsigned char unknown4a6[0x4b4 - 0x4a6];
    int (__fastcall *colorScript)(CreatedAnimationVmView *, int);
    LineLaserInitializationView *owner;
};

// Typed projection of the configuration in the complete laser allocation.
struct LineLaserConfigOwner
{
    unsigned char unknown000[0x454];
    LineLaserShapeView shape;
    LineLaserVmHooks bodyHooks;
};
typedef char LineLaserMotionGrowthOffset[(offsetof(LineLaserMotionView, growth) == 0x78) ? 1 : -1];
typedef char LineLaserMotionColorOffset[(offsetof(LineLaserMotionView, color) == 0x452) ? 1 : -1];
typedef char LineLaserShapeSize[(sizeof(LineLaserShapeView) == 0x1e8) ? 1 : -1];
typedef char LineLaserShapeOffset[(offsetof(LineLaserShapeView, originOffset) == 0x28) ? 1 : -1];
typedef char LineLaserSoundOffset[(offsetof(LineLaserShapeView, spawnSound) == 0x1e0) ? 1 : -1];
typedef char LineLaserHookOffset[(offsetof(LineLaserVmHooks, colorScript) == 0x4b4) ? 1 : -1];

__forceinline void InterruptAndAdvance(CreatedAnimationVmView &vm)
{
    AnimationVmView *animation = reinterpret_cast<AnimationVmView *>(&vm);
    if (animation->interruptCallback)
        animation->interruptCallback(animation, 2);
    animation->pendingInterrupt = 2;
    animation->Advance();
    animation->flags = (animation->flags & ~0xc0u) | 0x20u;
}

__forceinline void SetLaserTimer(StageTimerView *timer, int frame)
{
    if (!(timer->flags & 1))
    {
        timer->fraction = 0.0f;
        timer->current = 0;
        timer->previous = -999999;
        timer->scale = &g_AnimationTimeScale;
        timer->flags |= 1;
    }
    timer->current = frame;
    timer->fraction = static_cast<float>(frame);
    timer->previous = frame - 1;
}
}

// The straight-laser creation entry copies the complete configuration,
// initializes both animation VMs, and publishes the live motion state.
int LineLaserInitializationView::Initialize(const LineLaserConfigView *input)
{
    config = *input;
    LineLaserConfigOwner *configured = reinterpret_cast<LineLaserConfigOwner *>(this);
    LineLaserMotionView &motion = *reinterpret_cast<LineLaserMotionView *>(&base);
    short type = configured->shape.type;
    short color = configured->shape.color;
    motion.state = 2;
    motion.kind = 0;
    motion.type = type;
    motion.color = color;

    ResetCreatedAnimationVm(&body);
    int spriteType = motion.type;
    PlayerCameraLaserScoreView *manager = g_PlayerCameraLaserScore;
    configured->bodyHooks.colorScript = LineLaserColorScript;
    configured->bodyHooks.owner = this;
    int script = g_BulletSprites[spriteType].script;
    InitializeBulletAnimation(&body, manager->document, script);
    InterruptAndAdvance(body);
    body.flags = (body.flags & 0xe18fffffu) | 0x1800000u;

    int headScript = configured->shape.color + 0x36;
    AnimationDocumentView *document = g_PlayerCameraLaserScore->document;
    ResetCreatedAnimationVm(&head);
    LineLaserVmHooks &headHooks = *reinterpret_cast<LineLaserVmHooks *>(&head);
    headHooks.textWidth = 16;
    headHooks.textHeight = 16;
    InitializeDocumentAnimation(&head, document, headScript);
    InterruptAndAdvance(head);
    head.flags = (head.flags & 0xe1ffffffu) | 0x1000000u;

    SetLaserTimer(&base.timer438, 30);
    int sound = configured->shape.spawnSound;
    if (sound >= 0)
        PlayPositionedBulletSound(sound, 0.0f);
    SetLaserTimer(&base.timer028, 0);
    SetLaserTimer(&base.age, 0);

    motion.origin = configured->shape.origin;
    if (configured->shape.originOffset != 0.0f)
    {
        LaserRibbonVectorView offset;
        offset.FromAngleMagnitude(configured->shape.angle, configured->shape.originOffset);
        motion.origin.x += offset.x;
        motion.origin.y += offset.y;
    }
    // Keep the configured values across the motion-state stores and the
    // subsequent polar conversion (which does not read the state back).
    float length = configured->shape.length;
    motion.length = length;
    motion.width = configured->shape.width;
    double speed = configured->shape.speed;
    motion.speed = static_cast<float>(speed);
    double angle = configured->shape.angle;
    motion.angle = static_cast<float>(angle);
    if (configured->shape.initialLength < static_cast<double>(length))
        motion.growth = 0.01f;
    else
        motion.growth = 0.0f;
    motion.velocity.FromAngleMagnitude(static_cast<float>(angle), static_cast<float>(speed));
    return 0;
}
