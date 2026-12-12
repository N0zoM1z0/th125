#include "InfiniteLaserInitialize.hpp"
#include "LineLaserInitialize.hpp"
#include "LaserManagerLifecycle.hpp"
#include "LaserRibbonVector.hpp"
#include "AnimationRuntime.hpp"
#include "BulletSoundQueue.hpp"

namespace
{
struct InfiniteLaserMotionView
{
    unsigned char unknown000[0xc];
    int state, kind;
    unsigned char unknown014[0x50 - 0x14];
    CameraVector origin;
    LaserRibbonVectorView velocity;
    float angle, length, width, speed, growth;
    unsigned int unknown07c, id;
    unsigned char unknown084[0x450 - 0x84];
    short type, color;
};
struct InfiniteLaserShapeView
{
    CameraVector origin;
    unsigned char unknown00c[0xc];
    float angle;
    unsigned char unknown01c[8];
    float length;
    unsigned char unknown028[4];
    float speed;
    unsigned char unknown030[0x10];
    int spawnSound;
    unsigned int unknown044, id;
    float originOffset;
    short type, color;
    unsigned char unknown054[0x208 - 0x54];
};
struct InfiniteLaserVmHooks
{
    unsigned char unknown000[0x4a4];
    unsigned char textHeight, textWidth;
    unsigned char unknown4a6[0x4b4 - 0x4a6];
    int (__fastcall *colorScript)(CreatedAnimationVmView *, int);
    InfiniteLaserInitializationView *owner;
};

// Typed projection of the configuration in the complete laser allocation.
struct InfiniteLaserConfigOwner
{
    unsigned char unknown000[0x454];
    InfiniteLaserShapeView shape;
    unsigned int motionCounter;
    InfiniteLaserVmHooks bodyHooks;
};
typedef char InfiniteLaserMotionGrowthOffset[(offsetof(InfiniteLaserMotionView, growth) == 0x78) ? 1 : -1];
typedef char InfiniteLaserMotionColorOffset[(offsetof(InfiniteLaserMotionView, color) == 0x452) ? 1 : -1];
typedef char InfiniteLaserShapeSize[(sizeof(InfiniteLaserShapeView) == 0x208) ? 1 : -1];
typedef char InfiniteLaserShapeOffset[(offsetof(InfiniteLaserShapeView, originOffset) == 0x4c) ? 1 : -1];
typedef char InfiniteLaserSoundOffset[(offsetof(InfiniteLaserShapeView, spawnSound) == 0x40) ? 1 : -1];
typedef char InfiniteLaserHookOffset[(offsetof(InfiniteLaserVmHooks, colorScript) == 0x4b4) ? 1 : -1];

__forceinline void InterruptAndAdvance(CreatedAnimationVmView &vm)
{
    AnimationVmView *animation = reinterpret_cast<AnimationVmView *>(&vm);
    if (animation->interruptCallback)
        animation->interruptCallback(animation, 2);
    animation->pendingInterrupt = 2;
    animation->Advance();
    animation->flags = (animation->flags & ~0xc0u) | 0x20u;
}


}

// Infinite beams start in state three, with the configured identity and a
// separate width ramp. Both VMs use the same color selector as line lasers.
int InfiniteLaserInitializationView::Initialize(const InfiniteLaserConfigView *input)
{
    config = *input;
    InfiniteLaserConfigOwner *configured = reinterpret_cast<InfiniteLaserConfigOwner *>(this);
    InfiniteLaserMotionView &motion = *reinterpret_cast<InfiniteLaserMotionView *>(&base);
    short type = configured->shape.type;
    short color = configured->shape.color;
    motion.state = 3;
    motion.kind = 1;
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
    InfiniteLaserVmHooks &headHooks = *reinterpret_cast<InfiniteLaserVmHooks *>(&head);
    headHooks.textWidth = 16;
    headHooks.textHeight = 16;
    InitializeDocumentAnimation(&head, document, headScript);
    InterruptAndAdvance(head);
    head.flags = (head.flags & 0xe1ffffffu) | 0x1000000u;

    int sound = configured->shape.spawnSound;
    if (sound >= 0)
        PlayPositionedBulletSound(sound, 0.0f);

    motion.origin = configured->shape.origin;
    if (configured->shape.originOffset != 0.0f)
    {
        LaserRibbonVectorView offset;
        offset.FromAngleMagnitude(configured->shape.angle, configured->shape.originOffset);
        motion.origin.x += offset.x;
        motion.origin.y += offset.y;
    }
    motion.length = configured->shape.length;
    motion.width = 2.0f;
    motion.id = configured->shape.id;
    configured->motionCounter = 0;
    motion.speed = configured->shape.speed;
    motion.angle = configured->shape.angle;
    return 0;
}
