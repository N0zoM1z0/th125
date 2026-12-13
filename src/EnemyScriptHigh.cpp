#include "EnemyActorMotion.hpp"
#include "SecondaryScriptValues.hpp"
#include "LaserScriptLookup.hpp"
#include "StageSceneMesh.hpp"
#include "StageScriptCursor.hpp"
#include "PhotoCaptureRecords.hpp"
#include "NumericPopupQueue.hpp"
#include "AnimationVmVisibility.hpp"
#include "AnimationVmPlacement.hpp"
#include "AnimationVmActions.hpp"
#include "EnemyAttachmentAnimation.hpp"
#include "MainMenuTick.hpp"
#include "RuntimeCamera.hpp"
#include "PlayerCameraUpdate.hpp"
#include "PlayerLifecycle.hpp"
#include "Random.hpp"
#include "BulletUpdate.hpp"
#include "BulletCancel.hpp"
#include "LaserManagerArea.hpp"
#include "SceneMessage.hpp"
#include "SceneCompletionInitialize.hpp"
#include "GameState.hpp"
#include "BulletReward.hpp"
#include "BulletSoundQueue.hpp"
#include "StageTween.hpp"
#include "AngleMath.hpp"
#include <math.h>
#include <string.h>

using namespace EnemyPhoto;

namespace EnemyPhoto { void MarkPhotoEnemiesRemoved(); }

// Configurations written by the high script before the polymorphic factory
// copies them into the three live laser types.
struct ScriptLineLaser
{
    CameraVector origin;
    float angle, initialLength, length, extraLength, width, speed;
    unsigned short type;
    short color;
    float originOffset;
    unsigned int flags;
    BulletTransformRecord transforms[18];
    int spawnSound, reflectionSound;
};
struct ScriptInfiniteLaser
{
    CameraVector origin, velocity;
    float angle, angularVelocity, lengthCap, length, width, speed;
    int delayFrames, growFrames, activeFrames, fadeFrames;
    int spawnSound, reflectionSound;
    unsigned int id;
    float originOffset;
    unsigned short type;
    short color;
    unsigned int flags;
    BulletTransformRecord transforms[18];
};
struct ScriptCurvedLaser
{
    CameraVector origin;
    float angle, width, speed;
    unsigned short type;
    short color;
    int pointCount;
    float originOffset;
    unsigned int flags;
    BulletTransformRecord transforms[18];
    int sound, reflectionSound;
    void *actions;
    float startFrame;
};
typedef char ScriptLineLaserLayout[(sizeof(ScriptLineLaser) == 0x1e8 && offsetof(ScriptLineLaser, transforms) == 0x30) ? 1 : -1];
typedef char ScriptInfiniteLaserLayout[(sizeof(ScriptInfiniteLaser) == 0x208 && offsetof(ScriptInfiniteLaser, transforms) == 0x58) ? 1 : -1];
typedef char ScriptCurvedLaserLayout[(sizeof(ScriptCurvedLaser) == 0x1e8 && offsetof(ScriptCurvedLaser, transforms) == 0x28) ? 1 : -1];

int __stdcall CreateLaser(int kind, void *configuration);

struct HighEnemyInterrupt
{
    int shots, time;
    const char *onShots, *onTime;
};
struct HighEnemyInterruptView
{
    unsigned char unknown000[0x39d8];
    HighEnemyInterrupt records[8];
};

extern int g_ScriptRank;
extern int g_ScriptDifficulty;
struct PhotoRewardOffset : BulletVectorView { void FromAngleMagnitude(float angle, float magnitude); };
void __stdcall RefreshPolarPosition(EnemyPhoto::ActorPose *pose);
const CameraVector &__stdcall EnemyAnimationOrigin(const CameraVector &position);
void __stdcall StartMainMenuScript(const void *script, const MainMenuSpawnView *parameters);
void SelectEnemySpawnCamera();
extern D3DMATRIX g_EnemySpawnWorldTransform;
extern "C" CameraVector *WINAPI D3DXVec3Project(CameraVector *out, const CameraVector *in,
    const D3DVIEWPORT9 *viewport, const D3DMATRIX *projection, const D3DMATRIX *view, const D3DMATRIX *world);
extern CameraVector g_ActorZeroVector;
extern EnemyPhoto::ActorPair g_ActorZeroPair;
extern EnemyPhoto::ActorCallback g_ScriptActorUpdates[];
extern EnemyPhoto::ActorCallback g_ScriptActorHooks[];
extern EnemyPhoto::ActorCallback g_ScriptActorContacts[];
void DespawnAllBullets();
int ResetAndTransitionLasers();
void StartActorSceneScript(int id);
void FinishSceneCompletion();
void __stdcall BeginPhotoSceneResult(MenuTaskOwnerView *owner);
void __stdcall BeginPhotoReplayResult(MenuTaskOwnerView *owner);
float __stdcall ScriptDirectionFromDelta(float y, float x);

struct EnemySceneMenuView
{
    unsigned char unknown000[0x20];
    AnimationVmId banner;
    unsigned char unknown024[0x18];
    unsigned int flags;
};
struct EnemySceneScriptView
{
    unsigned char unknown000[0x8c];
    int finished;
};
struct EnemyGameTimingView
{
    unsigned char unknown000[0x64];
    int mode;
    unsigned int sceneFrames, modeFrames;
    unsigned char unknown070[0x24];
    StageTimerView secondaryTime, time;
};
typedef char EnemyGameTimingLayout[(offsetof(EnemyGameTimingView, secondaryTime) == 0x94 &&
    offsetof(EnemyGameTimingView, time) == 0xa8) ? 1 : -1];
unsigned short __stdcall NextRandom16(TextRandomStateView *state);

struct HighEnemyStage
{
    unsigned char prefix[0x54];
    EnemyPhoto::PhotoEnemy *bosses[8];
    unsigned int mode;
    AnimationDocumentView *animationDocuments[10];
};

static inline HighEnemyStage &EnemyStage()
{
    return *reinterpret_cast<HighEnemyStage *>(g_PlayerCameraEnemies);
}

struct EnemyVmGeometry
{
    unsigned char unknown000[0x2c];
    float angle;
    unsigned char unknown030[0x30];
    float width, height;
};

static void FinishEnemyAttachment(EnemyPhoto::PhotoEnemyMovement &move, int slot)
{
    AnimationVmId &id = move.attachments[slot];
    CreatedAnimationVmView *vm = reinterpret_cast<CreatedAnimationVmView *>(ResolveAnimationVmId(id));
    if (slot == 0)
    {
        const EnemyVmGeometry &geometry = *reinterpret_cast<EnemyVmGeometry *>(vm);
        move.visibleWidth = geometry.height * vm->scale040[1];
        move.visibleHeight = geometry.width * vm->scale040[0];
    }
    if (move.flags & 0x20) HideAnimationVm(id);
}

static void RetireEnemyAttachment(AnimationVmId &id)
{
    RetireAnimationVmById(id);
    id.value = 0;
}

static EnemyPhoto::PhotoEnemyLink *ActivePhotoEnemies()
{
    const unsigned char *manager = reinterpret_cast<unsigned char *>(g_PlayerCameraEnemies);
    return *reinterpret_cast<EnemyPhoto::PhotoEnemyLink *const *>(manager + 0xa0);
}

static EnemyPhoto::PhotoEnemy *FindActorByScriptId(int id)
{
    if (!id) return 0;
    EnemyPhoto::PhotoEnemyLink *link = ActivePhotoEnemies();
    for (; link; link = link->next)
        if (*reinterpret_cast<const int *>(reinterpret_cast<unsigned char *>(link->enemy) + 0x3a8c) == id)
            return link->enemy;
    return 0;
}

static void RemoveEnemyGroup(int group)
{
    EnemyPhoto::PhotoEnemyLink *link = ActivePhotoEnemies();
    while (link)
    {
        EnemyPhoto::PhotoEnemy &enemy = *link->enemy;
        link = link->next;
        const unsigned int flags = enemy.flags;
        if ((flags & 0xa0) || (flags & 0xc00400))
            if (!(flags & 0x100)) continue;
        if (*reinterpret_cast<const int *>(reinterpret_cast<unsigned char *>(&enemy) + 0x13f4) != group)
            continue;
        if (enemy.captureAnimation >= 0)
            CreateDocumentAnimation(EnemyStage().animationDocuments[enemy.captureDocument], enemy.captureAnimation, 4, 1, &enemy.position);
        enemy.flags |= 0x2000000;
    }
    AdvanceStageTimer(reinterpret_cast<StageTimerView *>(reinterpret_cast<unsigned char *>(g_PlayerCameraEnemies) + 0x88));
}

static void StartActorPairTween(EnemyPhoto::ActorPairTween &tween, int frames, int mode,
    const EnemyPhoto::ActorPair &initial, const EnemyPhoto::ActorPair &target)
{
    tween.duration = frames;
    tween.firstControl = g_ActorZeroPair;
    tween.secondControl = g_ActorZeroPair;
    tween.mode = mode;
    tween.initial = initial;
    tween.target = target;
    SetStageTimer(&tween.time, 0);
}

static float SpawnFloat(SecondaryVm *vm, int argument, float value)
{
    if (vm->instruction->references & (1u << argument))
        return ReadSecondaryFloatReference(vm, value);
    return value;
}

static int SpawnInt(SecondaryVm *vm, int argument, int value)
{
    if (vm->instruction->references & (1u << argument))
        return ReadSecondaryIntReference(vm, value);
    return value;
}

static inline HighEnemyInterrupt &Interrupt(PhotoEnemyMovement *move, int slot)
{
    return reinterpret_cast<HighEnemyInterruptView *>(move->actor)->records[slot];
}

static void ReleaseRewards(EnemyPhoto::ShotRewardBurst &rewards, const CameraVector &position)
{
    if (rewards.centerDrop)
        SpawnBulletReward(reinterpret_cast<const BulletVectorView *>(&position), -1);
    rewards.Scatter(position);
    rewards.centerDrop = 0;
}

static inline const char *InlineString(const SecondaryInstruction *instruction, unsigned int offset)
{
    return reinterpret_cast<const char *>(instruction) + offset;
}

static inline int RankBand(int rank)
{
    if (rank >= 600) return 4;
    if (rank >= 200) return 3;
    if (rank >= -200) return 2;
    if (rank >= -400) return 1;
    return 0;
}

static inline CameraVector LaserPatternOrigin(const PhotoEnemyMovement &move, int index)
{
    const BulletVectorView &offset = move.bulletOffsets[index];
    const BulletVectorView &origin = move.bulletOrigins[index];
    if (origin.z > static_cast<double>(0.9f))
    {
        const CameraVector absolute = {offset.x + origin.x, offset.y + origin.y, 0.0f};
        return absolute;
    }
    const CameraVector relative = {offset.x + move.world.position.x,
        offset.y + move.world.position.y, offset.z + move.world.position.z};
    return relative;
}

static inline float RepresentedFloat(unsigned int bits)
{
    SecondaryValue value;
    value.bits = bits;
    return value.real;
}

static inline CameraVector &LaserOrigin(LaserDataCaptureView *laser)
{
    return *reinterpret_cast<CameraVector *>(reinterpret_cast<unsigned char *>(laser) + 0x50);
}

static inline ScriptInfiniteLaser &InfiniteConfiguration(LaserDataCaptureView *laser)
{
    return *reinterpret_cast<ScriptInfiniteLaser *>(reinterpret_cast<unsigned char *>(laser) + 0x454);
}

static void TransitionScriptLaser(LaserDataCaptureView *laser)
{
    typedef int (__thiscall *Transition)(LaserDataCaptureView *, int, int);
    Transition transition = reinterpret_cast<const Transition *>(laser->vtable)[5];
    transition(laser, 0, 0);
}

static inline int PatternArgumentPair(int rank, bool fiveBands)
{
    if (!fiveBands) return rank < -512 ? 1 : rank < 512 ? 3 : 5;
    if (rank >= 600) return 9;
    if (rank >= 200) return 7;
    if (rank >= -200) return 5;
    return rank < -600 ? 1 : 3;
}

static inline short BlendPatternCount(int minimum, int maximum, int rank)
{
    const int scaled = static_cast<int>((static_cast<unsigned int>(maximum) - minimum) * (static_cast<unsigned int>(rank) + 1024));
    return static_cast<short>(static_cast<unsigned int>(minimum) + scaled / 2048);
}

inline int PhotoEnemyMovement::ReadScriptInt(int slot) const
{
    return ReadSecondaryIntArgument(CurrentScript(), slot);
}

inline float PhotoEnemyMovement::ReadScriptFloat(int slot) const
{
    return ReadSecondaryFloatArgument(CurrentScript(), slot);
}

int PhotoEnemyMovement::DispatchHighScript()
{
    const SecondaryInstruction *instruction = CurrentScript()->instruction;
    const double unchanged = -999999.0;
    const double pi = static_cast<double>(3.1415927f);
    const double quarterTurn = static_cast<double>(1.5707964f);
    switch (instruction->opcode)
    {
    case 0x100: case 0x101: case 0x104: case 0x105:
    case 0x109: case 0x10a: case 0x10b: case 0x10c:
    case 0x10e: case 0x10f: case 0x118:
    {
        const int opcode = instruction->opcode;
        if (((opcode >= 0x109 && opcode <= 0x10c) || opcode == 0x10f) && EnemyStage().bosses[0])
            break;
        const SecondaryValue *words = reinterpret_cast<const SecondaryValue *>(instruction + 1);
        const SecondaryValue *values = words + (words[0].integer + 4) / 4;
        MainMenuSpawnView parameters = {};
        const bool cameraRelative = opcode == 0x10e || opcode == 0x10f;
        const bool actorRelative = opcode == 0x100 || opcode == 0x109 || opcode == 0x118;
        const bool mirrored = opcode == 0x104 || opcode == 0x105 || opcode == 0x10b || opcode == 0x10c;
        if (cameraRelative)
        {
            parameters.position.x = SpawnFloat(CurrentScript(), 1, values[0].real) + g_RuntimeCamera3D.position.x;
            parameters.position.y = SpawnFloat(CurrentScript(), 2, values[1].real) + g_RuntimeCamera3D.position.y;
            parameters.position.z = SpawnFloat(CurrentScript(), 3, values[2].real);
        }
        else if (actorRelative || opcode == 0x104 || opcode == 0x10b)
        {
            const float x = world.position.x;
            parameters.position.x = SpawnFloat(CurrentScript(), 1, values[0].real) + x;
            const float y = world.position.y;
            parameters.position.y = SpawnFloat(CurrentScript(), 2, values[1].real) + y;
            if (actorRelative && (flags & 0x4000000))
            {
                const CameraVector worldPosition = {parameters.position.x, parameters.position.y, world.position.z};
                SelectEnemySpawnCamera();
                D3DXVec3Project(&parameters.position, &worldPosition, &g_RuntimeCamera3D.viewport,
                    &g_RuntimeCamera3D.projection, &g_RuntimeCamera3D.view, &g_EnemySpawnWorldTransform);
                parameters.position.x = static_cast<float>(parameters.position.x - 224.0);
                parameters.position.y = static_cast<float>(parameters.position.y - 16.0);
                parameters.position.z = 0.0f;
            }
        }
        else
        {
            parameters.position.x = SpawnFloat(CurrentScript(), 1, values[0].real);
            parameters.position.y = SpawnFloat(CurrentScript(), 2, values[1].real);
        }
        const int next = cameraRelative ? 3 : 2;
        parameters.initialValue = SpawnInt(CurrentScript(), next + 1, values[next].integer);
        parameters.value0c = SpawnInt(CurrentScript(), next + 2, values[next + 1].integer);
        parameters.value10 = SpawnInt(CurrentScript(), next + 3, values[next + 2].integer);
        parameters.flag18 = mirrored ? 1 : 0;
        parameters.flag1c = cameraRelative ? 1 : 0;
        memcpy(parameters.scriptArguments, spawnArguments, sizeof(spawnArguments));
        StartMainMenuScript(words + 1, &parameters);
        break;
    }
    case 0x102:
        attachmentDocument = ReadScriptInt(0);
        break;
    case 0x103:
    {
        const int slot = ReadScriptInt(0);
        const int request = ReadScriptInt(1);
        RetireEnemyAttachment(attachments[slot]);
        if (request >= 0)
        {
            const int script = ReadScriptInt(1);
            attachments[slot] = CreateEnemyAttachmentAnimation(EnemyStage().animationDocuments[attachmentDocument], script, scriptValue238 + 7);
            if (slot == 0)
            {
                mainAnimationScript = ReadScriptInt(1);
                mainAnimationDocument = attachmentDocument;
            }
            FinishEnemyAttachment(*this, slot);
        }
        break;
    }
    case 0x106:
    {
        const int slot = ReadScriptInt(0), script = ReadScriptInt(1);
        RetireEnemyAttachment(attachments[slot]);
        attachments[slot] = CreateEnemyAttachmentAnimation(EnemyStage().animationDocuments[attachmentDocument], script, 8);
        FinishEnemyAttachment(*this, slot);
        if (slot == 0)
        {
            flags |= 0x100000;
            motionScriptBase = mainAnimationScript = script;
            motionDirection = 0;
            mainAnimationDocument = attachmentDocument;
        }
        break;
    }
    case 0x107:
    case 0x110:
    case 0x111:
    {
        const bool worldSpace = (flags & 0x4000000) != 0;
        const int script = ReadScriptInt(1), document = ReadScriptInt(0);
        const unsigned int options = (worldSpace ? 0 : 1) | (instruction->opcode == 0x110 ? 0 : 2);
        AnimationVmId id = CreateDocumentAnimation(EnemyStage().animationDocuments[document], script, 9, options, &world.position);
        if (instruction->opcode == 0x111)
        {
            CreatedAnimationVmView *vm = reinterpret_cast<CreatedAnimationVmView *>(ResolveAnimationVmId(id));
            vm->position = worldSpace ? world.position : EnemyAnimationOrigin(world.position);
            reinterpret_cast<EnemyVmGeometry *>(vm)->angle = ReadScriptFloat(2);
            vm->flags |= 4;
        }
        break;
    }
    case 0x108:
    {
        const int document = ReadScriptInt(0), script = ReadScriptInt(1);
        CreateEnemyAttachmentAnimation(EnemyStage().animationDocuments[document], script, 9);
        break;
    }
    case 0x10d:
    case 0x112:
    {
        const int slot = ReadScriptInt(0);
        RetireEnemyAttachment(attachments[slot]);
        const int relative = instruction->opcode == 0x112 ? ReadScriptInt(1) : 0;
        attachments[slot] = CreateEnemyAttachmentAnimation(EnemyStage().animationDocuments[attachmentDocument], motionScriptBase + relative + 5, 8);
        FinishEnemyAttachment(*this, slot);
        break;
    }
    case 0x113:
    {
        const int slot = ReadScriptInt(0);
        const short interrupt = static_cast<short>(ReadScriptInt(1));
        SetAnimationInterruptById(attachments[slot], interrupt);
        break;
    }
    case 0x114:
        RetireEnemyAttachment(attachments[0]);
        attachments[0] = CreateEnemyAttachmentAnimation(EnemyStage().animationDocuments[attachmentDocument], motionScriptBase, 8);
        flags &= ~0x100000u;
        motionDirection = 0;
        mainAnimationScript = motionScriptBase;
        mainAnimationDocument = attachmentDocument;
        break;
    case 0x115:
    case 0x116:
    {
        const int slot = ReadScriptInt(0);
        CreatedAnimationVmView *vm = reinterpret_cast<CreatedAnimationVmView *>(ResolveAnimationVmId(attachments[slot]));
        const float first = ReadScriptFloat(1);
        if (instruction->opcode == 0x115)
        {
            if (vm)
            {
                vm->flags |= 4;
                reinterpret_cast<EnemyVmGeometry *>(vm)->angle = first;
            }
        }
        else
        {
            const float second = ReadScriptFloat(2);
            if (vm)
            {
                vm->flags |= 8;
                vm->scale040[0] = first;
                vm->scale040[1] = second;
            }
        }
        break;
    }
    case 0x117:
    {
        CameraVector &position = attachmentOffsets[ReadScriptInt(0)];
        position.x = ReadScriptFloat(1);
        position.y = ReadScriptFloat(2);
        position.z = 0.0f;
        break;
    }
    case 0x119:
    {
        const int parent = ReadScriptInt(1);
        attachmentParents[ReadScriptInt(0)] = parent;
        break;
    }
    case 0x11a:
        captureDocument = ReadScriptInt(0);
        captureAnimation = ReadScriptInt(1);
        break;
    case 0x12c:
    case 0x12e:
    {
        EnemyPhoto::ActorPose &pose = instruction->opcode == 0x12c ? base : offset;
        const float x = ReadScriptFloat(0), y = ReadScriptFloat(1);
        if (x > unchanged) pose.position.x = x;
        if (y > unchanged) pose.position.y = y;
        pose.flags &= ~3u;
        world.position.x = offset.position.x + base.position.x;
        world.position.y = offset.position.y + base.position.y;
        world.position.z = offset.position.z + base.position.z;
        ComposePosition();
        break;
    }
    case 0x12d:
    case 0x12f:
    {
        const bool useBase = instruction->opcode == 0x12d;
        EnemyPhoto::ActorPose &pose = useBase ? base : offset;
        StageVectorTween &tween = useBase ? basePosition : offsetPosition;
        const float x = ReadScriptFloat(2), y = ReadScriptFloat(3);
        if (ReadScriptInt(0) < 1)
            tween.duration = 0;
        else
        {
            tween.duration = ReadScriptInt(0);
            tween.control1 = g_ActorZeroVector;
            tween.control2 = g_ActorZeroVector;
            tween.mode = ReadScriptInt(1);
            tween.initial = pose.position;
            tween.target.x = (x > unchanged) ? x : pose.position.x;
            tween.target.y = (y > unchanged) ? y : pose.position.y;
            tween.target.z = 0.0f;
            SetStageTimer(&tween.time, 0);
            pose.flags &= ~3u;
        }
        break;
    }
    case 0x130:
    case 0x132:
    case 0x148:
    case 0x14a:
    {
        EnemyPhoto::ActorPose &pose = (instruction->opcode == 0x130 || instruction->opcode == 0x148) ? base : offset;
        float angle = ReadScriptFloat(0);
        const float speed = ReadScriptFloat(1);
        if (angle > unchanged)
        {
            if ((flags & 0x80000) && (instruction->opcode == 0x130 || instruction->opcode == 0x132))
                angle = NormalizeAngle(static_cast<float>(quarterTurn - NormalizeAngle(static_cast<float>(angle - quarterTurn))));
            pose.angle = NormalizeAngle(NormalizeAngle(angle));
        }
        pose.flags &= ~3u;
        if (speed > unchanged) pose.speed = speed;
        break;
    }
    case 0x131:
    case 0x133:
    case 0x149:
    case 0x14b:
    {
        const bool useBase = instruction->opcode == 0x131 || instruction->opcode == 0x149;
        EnemyPhoto::ActorPose &pose = useBase ? base : offset;
        EnemyPhoto::ActorPairTween &tween = useBase ? baseAngleSpeed : offsetAngleSpeed;
        float angle = ReadScriptFloat(2), speed = ReadScriptFloat(3);
        if (ReadScriptInt(0) < 1)
            tween.duration = 0;
        else
        {
            tween.mode = ReadScriptInt(1);
            if (tween.mode == 7)
            {
                if (angle <= unchanged) angle = 0.0f;
                if (speed <= unchanged) speed = 0.0f;
            }
            else
            {
                if (angle <= unchanged) angle = pose.angle;
                else if ((flags & 0x80000) && (instruction->opcode == 0x131 || instruction->opcode == 0x133))
                    angle = NormalizeAngle(static_cast<float>(quarterTurn - NormalizeAngle(static_cast<float>(angle - quarterTurn))));
                if (speed <= unchanged) speed = pose.speed;
            }
            float initial = pose.angle;
            const float difference = initial - angle;
            if (fabs(difference) >= pi)
            {
                if (angle <= initial) angle = static_cast<float>(angle + 2.0*pi);
                else initial = static_cast<float>(initial + 2.0*pi);
            }
            tween.duration = ReadScriptInt(0);
            tween.firstControl = g_ActorZeroPair;
            tween.secondControl = g_ActorZeroPair;
            tween.initial = EnemyPhoto::ActorPair(initial, pose.speed);
            tween.target = EnemyPhoto::ActorPair(angle, speed);
            SetStageTimer(&tween.time, 0);
            pose.flags &= ~3u;
        }
        break;
    }
    case 0x134:
    case 0x136:
    {
        EnemyPhoto::ActorPose &pose = instruction->opcode == 0x134 ? base : offset;
        const float angle = ReadScriptFloat(0), speed = ReadScriptFloat(1), radius = ReadScriptFloat(2), radialSpeed = ReadScriptFloat(3);
        if (!(pose.flags & 1)) pose.velocity = pose.position;
        if (angle > unchanged) pose.angle = NormalizeAngle(NormalizeAngle(angle));
        if (speed > unchanged) pose.speed = speed;
        if (radius > unchanged) pose.distance = radius;
        if (radialSpeed > unchanged) pose.radialSpeed = radialSpeed;
        pose.flags |= 1;
        RefreshPolarPosition(&pose);
        ComposePosition();
        break;
    }
    case 0x135:
    case 0x137:
    case 0x141:
    case 0x143:
    {
        using namespace EnemyPhoto;
        const bool useBase = instruction->opcode == 0x135 || instruction->opcode == 0x141;
        const bool ellipse = instruction->opcode == 0x141 || instruction->opcode == 0x143;
        ActorPose &pose = useBase ? base : offset;
        ActorPairTween &speed = useBase ? baseAngleSpeed : offsetAngleSpeed;
        ActorPairTween &radius = useBase ? baseDistance : offsetDistance;
        ActorPairTween &axis = useBase ? baseAxisStretch : offsetAxisStretch;
        const float targetSpeed = ReadScriptFloat(2), targetRadius = ReadScriptFloat(3), targetRadialSpeed = ReadScriptFloat(4);
        ActorPair ellipseTarget;
        if (ellipse)
        {
            const float tilt = ReadScriptFloat(5), stretch = ReadScriptFloat(6);
            ellipseTarget = ActorPair(tilt > unchanged ? tilt : pose.tilt, stretch > unchanged ? stretch : pose.stretch);
        }
        const ActorPair speedEnd(0.0f, targetSpeed > unchanged ? targetSpeed : pose.speed);
        const ActorPair radialEnd(targetRadius > unchanged ? targetRadius : pose.distance,
            targetRadialSpeed > unchanged ? targetRadialSpeed : pose.radialSpeed);
        const int frames = ReadScriptInt(0), mode = ReadScriptInt(1);
        if (frames < 1)
        {
            speed.duration = radius.duration = 0;
            if (ellipse) axis.duration = 0;
        }
        else
        {
            StartActorPairTween(speed, frames, mode, ActorPair(0.0f, pose.speed), speedEnd);
            StartActorPairTween(radius, frames, mode, ActorPair(pose.distance, pose.radialSpeed), radialEnd);
            if (ellipse)
            {
                StartActorPairTween(axis, frames, mode, ActorPair(pose.tilt, pose.stretch), ellipseTarget);
                pose.flags |= 3;
                pose.velocity = pose.position;
            }
            else pose.flags |= 1;
            RefreshPolarPosition(&pose);
            ComposePosition();
        }
        break;
    }
    case 0x138:
    case 0x139:
    {
        using namespace EnemyPhoto;
        const bool useBase = instruction->opcode == 0x138;
        ActorPose &pose = useBase ? base : offset;
        ActorPairTween &tween = useBase ? baseAngleSpeed : offsetAngleSpeed;
        float angle;
        if (world.position.x < clampX - clampWidth * 0.25)
            angle = static_cast<float>(NextBulletRandomAngle() / 3.0);
        else if (world.position.x > clampX + clampWidth * 0.25)
            angle = NormalizeAngle(static_cast<float>(NextBulletRandomAngle() / 3.0 + pi));
        else
        {
            const bool playerIsRight = g_PlayerSystem->position.x > world.position.x;
            angle = static_cast<float>(NextBulletRandomAngle() * 0.25);
            const bool third = NextRandom16(&g_TextRandomState) % 3 == 0;
            if (playerIsRight == third) angle = static_cast<float>(angle + pi);
        }
        if (world.position.y < clampY - clampHeight * 0.25)
            angle = static_cast<float>(fabs(angle));
        else if (world.position.y > clampY + clampHeight * 0.25)
            angle = static_cast<float>(-fabs(angle));
        if (fabs(static_cast<float>(angle + quarterTurn)) < static_cast<double>(0.05f))
            angle = angle < -quarterTurn ? -1.6207963f : -1.5207964f;
        else if (fabs(static_cast<float>(angle - quarterTurn)) < 0.05)
            angle = angle < quarterTurn ? 1.5207964f : 1.6207963f;
        const int mode = ReadScriptInt(1);
        const float speed = ReadScriptFloat(2);
        const int frames = ReadScriptInt(0);
        StartActorPairTween(tween, frames, mode, ActorPair(angle, speed), ActorPair(angle, 0.0f));
        pose.flags &= ~3u;
        break;
    }
    case 0x13a:
        base.position = EnemyStage().bosses[0]->position;
        break;
    case 0x13b:
        offset.position = EnemyStage().bosses[0]->position;
        break;
    case 0x13c:
    case 0x13d:
    {
        CameraVector &position = (instruction->opcode == 0x13c ? base : offset).position;
        const float x = ReadScriptFloat(0), y = ReadScriptFloat(1), z = ReadScriptFloat(2);
        position.x += x;
        position.y += y;
        position.z += z;
        ComposePosition();
        break;
    }
    case 0x13e:
    case 0x13f:
    {
        EnemyPhoto::ActorPose &pose = instruction->opcode == 0x13e ? base : offset;
        const float x = ReadScriptFloat(0), y = ReadScriptFloat(1);
        if (x > unchanged) pose.velocity.x = x;
        if (y > unchanged) pose.velocity.y = y;
        RefreshPolarPosition(&pose);
        ComposePosition();
        // These two labels continue into the ellipse setup (offset pose).
    }
    case 0x140:
    case 0x142:
    {
        EnemyPhoto::ActorPose &pose = instruction->opcode == 0x140 ? base : offset;
        const float angle = ReadScriptFloat(0), speed = ReadScriptFloat(1), radius = ReadScriptFloat(2), radialSpeed = ReadScriptFloat(3);
        const float tilt = ReadScriptFloat(4), stretch = ReadScriptFloat(5);
        if (!(pose.flags & 1)) pose.velocity = pose.position;
        if (angle > unchanged) pose.angle = NormalizeAngle(NormalizeAngle(angle));
        if (speed > unchanged) pose.speed = speed;
        if (radius > unchanged) pose.distance = radius;
        if (radialSpeed > unchanged) pose.radialSpeed = radialSpeed;
        if (tilt > unchanged) pose.tilt = NormalizeAngle(tilt);
        pose.flags |= 3;
        if (stretch > unchanged) pose.stretch = stretch;
        RefreshPolarPosition(&pose);
        ComposePosition();
        break;
    }
    case 0x144:
        flags = (flags & ~0x80000u) | ((static_cast<unsigned int>(ReadScriptInt(0)) & 1) << 19);
        break;
    case 0x145:
    case 0x146:
    {
        const bool useBase = instruction->opcode == 0x145;
        EnemyPhoto::ActorPose &pose = useBase ? base : offset;
        StageVectorTween &tween = useBase ? basePosition : offsetPosition;
        const float x = ReadScriptFloat(3), y = ReadScriptFloat(4);
        const CameraVector control1 = {ReadScriptFloat(1), ReadScriptFloat(2), 0.0f};
        const CameraVector control2 = {ReadScriptFloat(5), ReadScriptFloat(6), 0.0f};
        tween.duration = ReadScriptInt(0);
        tween.control1 = control1;
        tween.control2 = control2;
        tween.mode = 8;
        tween.initial = pose.position;
        tween.target.x = x > unchanged ? x : pose.position.x;
        tween.target.y = y > unchanged ? y : pose.position.y;
        tween.target.z = 0.0f;
        SetStageTimer(&tween.time, 0);
        pose.flags &= ~3u;
        break;
    }
    case 0x147:
        base.position.x += offset.position.x;
        base.position.y += offset.position.y;
        base.position.z += offset.position.z;
        offset.position = g_ActorZeroVector;
        offset.speed = base.speed = 0.0f;
        offset.velocity = base.velocity = g_ActorZeroVector;
        offset.flags &= ~3u;
        base.flags &= ~3u;
        basePosition.duration = offsetPosition.duration = 0;
        baseAngleSpeed.duration = offsetAngleSpeed.duration = 0;
        baseDistance.duration = offsetDistance.duration = 0;
        baseAxisStretch.duration = offsetAxisStretch.duration = 0;
        break;
    case 0x14c:
        base.position = FindActorByScriptId(ReadScriptInt(0))->position;
        break;
    case 0x14d:
        offset.position = FindActorByScriptId(ReadScriptInt(0))->position;
        break;
    case 0x190:
        photoWidth = ReadScriptFloat(0);
        photoHeight = ReadScriptFloat(1);
        break;
    case 0x191:
        contactWidth = ReadScriptFloat(0);
        contactHeight = ReadScriptFloat(1);
        break;
    case 0x192:
        flags |= static_cast<unsigned int>(ReadScriptInt(0));
        if (flags & 0x20)
            for (int i = 0; i < 16; ++i) HideAnimationVm(attachments[i]);
        break;
    case 0x193:
        flags &= ~static_cast<unsigned int>(ReadScriptInt(0));
        if (!(flags & 0x20))
            for (int i = 0; i < 16; ++i) ShowAnimationVm(attachments[i]);
        break;
    case 0x194:
        flags |= 0x20000;
        clampX = ReadScriptFloat(0);
        clampY = ReadScriptFloat(1);
        clampWidth = ReadScriptFloat(2);
        clampHeight = ReadScriptFloat(3);
        break;
    case 0x195:
        flags &= ~0x20000u;
        break;
    case 0x196:
        shotRewards.count = shotRewards.pending = 0;
        break;
    case 0x197:
    {
        const int slot = ReadScriptInt(0);
        const int value = ReadScriptInt(1);
        reinterpret_cast<int *>(&shotRewards)[slot] = value;
        break;
    }
    case 0x198:
    {
        const float y = ReadScriptFloat(1);
        shotRewards.radiusX = ReadScriptFloat(0);
        shotRewards.radiusY = y;
        break;
    }
    case 0x199:
        ReleaseRewards(shotRewards, world.position);
        break;
    case 0x19a:
        shotRewards.centerDrop = ReadScriptInt(0);
        break;
    case 0x19b:
    {
        const int count = ReadScriptInt(0);
        shotLimit = shotCounter = shotsRemaining = count;
        if (flags & 0x800000) flags |= 0x40000000;
        shotFrameLimit = static_cast<int>(static_cast<unsigned int>(count) * 7);
        break;
    }
    case 0x19c:
    {
        const int slot = ReadScriptInt(0);
        EnemyStage().mode &= ~1u;
        if (slot < 0)
        {
            if (flags & 0x800000) EnemyStage().bosses[bossSlot] = 0;
            flags &= ~0x800000u;
        }
        else
        {
            flags |= 0x800000;
            EnemyStage().bosses[slot] = actor;
            bossSlot = slot;
        }
        break;
    }
    case 0x19d:
        SetStageTimer(&scriptTime, 0);
        break;
    case 0x19e:
    {
        const int timeLimit = ReadScriptInt(2);
        const int shotLimit = ReadScriptInt(1);
        HighEnemyInterrupt &entry = Interrupt(this, ReadScriptInt(0));
        entry.shots = shotLimit;
        if (shotLimit >= 0)
        {
            entry.time = timeLimit;
            entry.onShots = entry.onTime = InlineString(instruction, 0x20);
        }
        break;
    }
    case 0x19f:
        SetStageTimer(&contactTimer, ReadScriptInt(0));
        break;
    case 0x1a0:
    {
        const float x = world.position.x;
        PlayPositionedBulletSound(ReadScriptInt(0), x);
        break;
    }
    case 0x1a1:
    {
        const int value1 = ReadScriptInt(2), value0 = ReadScriptInt(1), duration = ReadScriptInt(0);
        StartSceneMessage(1, duration, value0, value1, 73);
        break;
    }
    case 0x1a2:
        StartActorSceneScript(ReadScriptInt(0));
        DespawnAllBullets();
        TransitionActiveLasers(0);
        EnemyPhoto::MarkPhotoEnemiesRemoved();
        break;
    case 0x1a3:
    {
        const EnemySceneScriptView *sceneScript = reinterpret_cast<const EnemySceneScriptView *>(g_SceneRefresh->suppressed);
        if (sceneScript && !sceneScript->finished) return -1;
        break;
    }
    case 0x1a4:
        if (EnemyStage().bosses[0]) return -1;
        break;
    case 0x1a5:
        Interrupt(this, ReadScriptInt(0)).onTime = InlineString(instruction, 0x18);
        break;
    case 0x1a6: case 0x1ac: case 0x1b5: case 0x1b6: case 0x1b7:
    {
        char name[0x50];
        const SecondaryValue *packed = reinterpret_cast<const SecondaryValue *>(instruction + 1);
        const int length = packed[3].integer;
        const unsigned char *encrypted = reinterpret_cast<const unsigned char *>(packed + 4);
        unsigned char mask = 0x77, step = 7;
        for (int i = 0; i < length; ++i)
        {
            name[i] = encrypted[i] ^ mask;
            mask += step;
            step += 0x10;
        }
        int index = ReadScriptInt(0);
        if (instruction->opcode >= 0x1b5 && instruction->opcode <= 0x1b7)
            index += g_ScriptDifficulty - (instruction->opcode - 0x1b5);
        ReadScriptInt(2);
        const int parameter = ReadScriptInt(1);
        InitializeSceneCompletion(name, index, parameter);
        secondaryFlags |= 1;
        shotFrameLimit = static_cast<int>(static_cast<unsigned int>(shotLimit) * 7);
        SetStageTimer(&scriptTime, 0);
        break;
    }
    case 0x1a7:
        FinishSceneCompletion();
        secondaryFlags &= ~1u;
        break;
    case 0x1a8:
    {
        EnemyGameTimingView &timing = reinterpret_cast<EnemyGameTimingView &>(g_GameState);
        const int mode = ReadScriptInt(0);
        const int previous = timing.mode;
        timing.mode = mode;
        if (mode != previous) timing.modeFrames = 0;
        break;
    }
    case 0x1a9:
        EnemyPhoto::MarkPhotoEnemiesRemoved();
        break;
    case 0x1aa:
    {
        const float radius = ReadScriptFloat(0);
        spawnExclusionDistanceSquared = radius * radius;
        break;
    }
    case 0x1ad:
    case 0x1ae:
    {
        const int slot = instruction->opcode == 0x1ad ? (g_ScriptRank < 512 ? 0 : 2) : RankBand(g_ScriptRank);
        float *output = SecondaryFloatDestination(CurrentScript(), 0);
        *output = ReadScriptFloat(slot);
        break;
    }
    case 0x1af:
    {
        const float low = ReadScriptFloat(1);
        const float high = ReadScriptFloat(2);
        const float value = static_cast<float>((g_ScriptRank + 1024.0) * (high - low) * (1.0 / 2048.0) + low);
        *SecondaryFloatDestination(CurrentScript(), 0) = value;
        break;
    }
    case 0x1b0:
    case 0x1b1:
    {
        const int slot = instruction->opcode == 0x1b0 ? (g_ScriptRank < 512 ? 0 : 2) : RankBand(g_ScriptRank);
        int *output = SecondaryIntDestination(CurrentScript());
        *output = ReadScriptInt(slot);
        break;
    }
    case 0x1b2:
    {
        const int low = ReadScriptInt(1);
        const int high = ReadScriptInt(2);
        const int product = static_cast<int>((static_cast<unsigned int>(high) - low) * (static_cast<unsigned int>(g_ScriptRank) + 1024));
        int *output = SecondaryIntDestination(CurrentScript());
        *output = static_cast<int>(static_cast<unsigned int>(product / 2048) + low);
        break;
    }
    case 0x1b3:
        if (static_cast<unsigned int>(g_ScriptDifficulty) <= 4)
        {
            int *output = SecondaryIntDestination(CurrentScript());
            *output = ReadScriptInt(g_ScriptDifficulty < 3 ? g_ScriptDifficulty + 1 : 4);
        }
        break;
    case 0x1b4:
        if (static_cast<unsigned int>(g_ScriptDifficulty) <= 4)
        {
            const float value = ReadScriptFloat(g_ScriptDifficulty < 3 ? g_ScriptDifficulty + 1 : 4);
            *SecondaryFloatDestination(CurrentScript(), 0) = value;
        }
        break;
    case 0x1b9:
        SetStageTimer(&contactCooldown, ReadScriptInt(0));
        break;
    case 0x1ba:
        reinterpret_cast<EnemySceneMenuView *>(g_SceneTaskOwner4B6780)->flags |= 8;
        break;
    case 0x1bb:
    {
        EnemySceneMenuView &menu = *reinterpret_cast<EnemySceneMenuView *>(g_SceneTaskOwner4B6780);
        menu.flags |= 0x10;
        RetireAnimationVmById(menu.banner);
        menu.banner.value = 0;
        break;
    }
    case 0x1bc:
        flags = (flags & ~0x8000000u) | ((static_cast<unsigned int>(ReadScriptInt(0)) & 1u) << 27);
        break;
    case 0x1bd:
        ResetAndTransitionLasers();
        break;
    case 0x1be:
    {
        flags = (flags & ~0x10000000u) | ((static_cast<unsigned int>(ReadScriptInt(0)) & 1u) << 28);
        const int limit = ReadScriptInt(1);
        flags &= ~0x20000000u;
        motionLimit = limit;
        savedMotionScript = motionScriptBase;
        break;
    }
    case 0x1bf:
        g_AnimationTimeScale = ReadScriptFloat(0);
        break;
    case 0x1c0:
    {
        const int slot = static_cast<unsigned int>(g_ScriptDifficulty) < 3 ? g_ScriptDifficulty : 3;
        const float frames = static_cast<float>(ReadScriptInt(slot));
        CurrentScript()->time -= frames;
        break;
    }
    case 0x1c1:
        flags = (flags & ~0x80000000u) | (static_cast<unsigned int>(ReadScriptInt(0)) << 31);
        break;
    case 0x1c2:
        scriptValue234 = ReadScriptInt(0);
        break;
    case 0x1c3:
        RemoveEnemyGroup(ReadScriptInt(0));
        break;
    case 0x1c4:
        scriptValue238 = ReadScriptInt(0);
        break;
    case 0x1c5:
        scriptValue27bc = ReadScriptInt(0);
        break;
    case 0x1c7:
    {
        const bool exists = FindActorByScriptId(ReadScriptInt(1)) != 0;
        *SecondaryIntDestination(CurrentScript()) = exists;
        break;
    }
    case 0x1c8:
    {
        const CameraVector &position = FindActorByScriptId(ReadScriptInt(2))->position;
        *SecondaryFloatDestination(CurrentScript(), 0) = position.x;
        *SecondaryFloatDestination(CurrentScript(), 1) = position.y;
        break;
    }
    case 0x1c9:
        if (g_SceneController->mode74 == 0) BeginPhotoSceneResult(g_SceneTaskOwner4B68C0);
        else BeginPhotoReplayResult(g_SceneTaskOwner4B68C0);
        g_AnimationTimeScale = 1.0f;
        break;
    case 0x1ca:
    {
        const int frame = ReadScriptInt(0);
        EnemyGameTimingView &timing = reinterpret_cast<EnemyGameTimingView &>(g_GameState);
        SetStageTimer(&timing.time, frame);
        SetStageTimer(&timing.secondaryTime, frame);
        break;
    }
    case 0x1cb:
        statusDuration = ReadScriptInt(0);
        SetStageTimer(&statusTime, statusDuration);
        statusEffect = CreateDocumentAnimation(g_PlayerCameraHud->document, 43, 23, 1, &world.position);
        g_BulletSoundPlayer.Play(62);
        break;
    case 0x1cc:
        *reinterpret_cast<float *>(reinterpret_cast<unsigned char *>(g_PlayerCameraHud) + 0xa3e0) = ReadScriptFloat(0);
        break;
    case 0x1cd:
        g_BulletRewardManager->chargeScale = ReadScriptFloat(0);
        break;
    case 0x1ce:
        callbackParameter = ReadScriptInt(0);
        break;
    case 0x1cf:
        namedCallback = InlineString(instruction, 0x14);
        break;
    case 0x1f4:
    {
        const int slot = ReadScriptInt(0);
        BulletSpawnPattern &pattern = bulletPatterns[slot];
        memset(&pattern, 0, sizeof(pattern));
        pattern.count1 = 1;
        pattern.angle = 0.0f;
        pattern.count2 = 1;
        pattern.speed1 = 2.0f;
        pattern.spawnSound = 22;
        pattern.transformSound = 40;
        pattern.flags = 0x83;
        bulletOffsets[slot].x = bulletOffsets[slot].y = 0.0f;
        bulletOrigins[slot].x = bulletOrigins[slot].y = bulletOrigins[slot].z = 0.0f;
        break;
    }
    case 0x1f5:
    {
        const int slot = ReadScriptInt(0);
        BulletSpawnPattern &pattern = bulletPatterns[slot];
        const BulletVectorView &offset = bulletOffsets[slot];
        const BulletVectorView &origin = bulletOrigins[slot];
        if (origin.z > static_cast<double>(0.9f))
        {
            pattern.position.x = origin.x + offset.x;
            pattern.position.y = origin.y + offset.y;
            pattern.position.z = 0.0f;
        }
        else
        {
            pattern.position.x = offset.x + world.position.x;
            pattern.position.y = offset.y + world.position.y;
            pattern.position.z = offset.z + world.position.z;
        }
        g_BulletManager->spawnExclusionDistanceSquared = spawnExclusionDistanceSquared;
        SpawnBulletPattern(&pattern);
        g_BulletManager->spawnExclusionDistanceSquared = 0.0f;
        break;
    }
    case 0x1f6:
    {
        BulletSpawnPattern &pattern = bulletPatterns[ReadScriptInt(0)];
        pattern.type = static_cast<unsigned short>(ReadScriptInt(1));
        pattern.color = static_cast<short>(ReadScriptInt(2));
        break;
    }
    case 0x1f7:
    {
        BulletVectorView &offset = bulletOffsets[ReadScriptInt(0)];
        offset.x = ReadScriptFloat(1);
        offset.y = ReadScriptFloat(2);
        break;
    }
    case 0x1f8:
    {
        BulletSpawnPattern &pattern = bulletPatterns[ReadScriptInt(0)];
        pattern.angle = ReadScriptFloat(1);
        pattern.angleStep = ReadScriptFloat(2);
        break;
    }
    case 0x1f9:
    case 0x202:
    case 0x203:
    {
        BulletSpawnPattern &pattern = bulletPatterns[ReadScriptInt(0)];
        const int pair = instruction->opcode == 0x1f9 ? 1 : PatternArgumentPair(g_ScriptRank, instruction->opcode == 0x203);
        pattern.speed1 = ReadScriptFloat(pair);
        pattern.speed2 = ReadScriptFloat(pair + 1);
        break;
    }
    case 0x1fa:
    case 0x205:
    case 0x206:
    {
        BulletSpawnPattern &pattern = bulletPatterns[ReadScriptInt(0)];
        const int pair = instruction->opcode == 0x1fa ? 1 : PatternArgumentPair(g_ScriptRank, instruction->opcode == 0x206);
        pattern.count1 = static_cast<short>(ReadScriptInt(pair));
        pattern.count2 = static_cast<short>(ReadScriptInt(pair + 1));
        break;
    }
    case 0x1fb:
    {
        BulletSpawnPattern &pattern = bulletPatterns[ReadScriptInt(0)];
        pattern.aimMode = static_cast<unsigned short>(ReadScriptInt(1));
        break;
    }
    case 0x1fc:
    {
        BulletSpawnPattern &pattern = bulletPatterns[ReadScriptInt(0)];
        pattern.spawnSound = ReadScriptInt(1);
        pattern.transformSound = ReadScriptInt(2);
        break;
    }
    case 0x1fd:
    {
        BulletSpawnPattern &pattern = bulletPatterns[ReadScriptInt(0)];
        BulletTransformRecord &record = pattern.transforms[ReadScriptInt(1)];
        record.allowWhileActive = ReadScriptInt(2);
        record.kind = ReadScriptInt(3);
        record.argument0 = ReadScriptInt(4);
        record.argument1 = ReadScriptInt(5);
        record.value0 = ReadScriptFloat(6);
        record.value1 = ReadScriptFloat(7);
        break;
    }
    case 0x1fe:
        DespawnAllBullets();
        TransitionActiveLasers(1);
        break;
    case 0x1ff:
    {
        const int dst = ReadScriptInt(0);
        const int src = ReadScriptInt(1);
        bulletPatterns[dst] = bulletPatterns[src];
        bulletOffsets[dst] = bulletOffsets[src];
        bulletOrigins[dst] = bulletOrigins[src];
        break;
    }
    case 0x200: case 0x201: case 0x214: case 0x215:
    {
        const float radius = ReadScriptFloat(0);
        const bool cullable = instruction->opcode == 0x214 || instruction->opcode == 0x215;
        const BulletVectorView *center = reinterpret_cast<const BulletVectorView *>(&world.position);
        if (cullable) CancelCullableBulletsNear(center, radius);
        else CancelBulletsNear(center, radius);
        ApplyLaserArea(&world.position, radius, (instruction->opcode == 0x200 || instruction->opcode == 0x214) ? 1 : 0);
        break;
    }
    case 0x204:
    {
        BulletSpawnPattern &pattern = bulletPatterns[ReadScriptInt(0)];
        const float low1 = ReadScriptFloat(1), low2 = ReadScriptFloat(2), high1 = ReadScriptFloat(3), high2 = ReadScriptFloat(4);
        pattern.speed1 = static_cast<float>((high1 - low1) * (g_ScriptRank + 1024.0) * (1.0 / 2048.0) + low1);
        pattern.speed2 = static_cast<float>((high2 - low2) * (g_ScriptRank + 1024.0) * (1.0 / 2048.0) + low2);
        break;
    }
    case 0x207:
    {
        BulletSpawnPattern &pattern = bulletPatterns[ReadScriptInt(0)];
        const int low1 = ReadScriptInt(1), low2 = ReadScriptInt(2), high1 = ReadScriptInt(3), high2 = ReadScriptInt(4);
        pattern.count1 = BlendPatternCount(low1, high1, g_ScriptRank);
        pattern.count2 = BlendPatternCount(low2, high2, g_ScriptRank);
        break;
    }
    case 0x208:
    {
        const double playerX = g_PlayerSystem->position.x;
        const double playerY = g_PlayerSystem->position.y;
        const float x = static_cast<float>(playerX - ReadScriptFloat(1));
        const float y = static_cast<float>(playerY - ReadScriptFloat(2));
        const float angle = ScriptDirectionFromDelta(y, x);
        *SecondaryFloatDestination(CurrentScript(), 0) = angle;
        break;
    }
    case 0x209:
    {
        BulletSpawnPattern &pattern = bulletPatterns[ReadScriptInt(0)];
        const int lane = static_cast<unsigned int>(g_ScriptDifficulty) < 3 ? g_ScriptDifficulty : 3;
        pattern.speed1 = ReadScriptFloat(lane + 1);
        pattern.speed2 = ReadScriptFloat(lane + 5);
        break;
    }
    case 0x20a:
    {
        BulletSpawnPattern &pattern = bulletPatterns[ReadScriptInt(0)];
        const int lane = static_cast<unsigned int>(g_ScriptDifficulty) < 3 ? g_ScriptDifficulty : 3;
        pattern.count1 = static_cast<short>(ReadScriptInt(lane + 1));
        pattern.count2 = static_cast<short>(ReadScriptInt(lane + 5));
        break;
    }
    case 0x20b:
    {
        BulletVectorView &offset = bulletOffsets[ReadScriptInt(0)];
        const float angle = ReadScriptFloat(1);
        const float magnitude = ReadScriptFloat(2);
        PhotoRewardOffset vector;
        vector.FromAngleMagnitude(angle, magnitude);
        offset.x = vector.x;
        offset.y = vector.y;
        break;
    }
    case 0x20c:
    {
        BulletSpawnPattern &pattern = bulletPatterns[ReadScriptInt(0)];
        pattern.spawnRadius = ReadScriptFloat(1);
        break;
    }
    case 0x20d:
    {
        BulletVectorView &position = bulletOrigins[ReadScriptInt(0)];
        position.x = ReadScriptFloat(1);
        position.y = ReadScriptFloat(2);
        position.z = position.x >= -990.0 ? 1.0f : 0.0f;
        break;
    }
    case 0x20e:
        if (lensMesh) delete lensMesh;
        lensMesh = 0;
        lensRadiusTarget = ReadScriptFloat(0);
        lensRadius = 16.0f;
        lensColor = static_cast<unsigned int>(ReadScriptInt(1));
        lensPhaseX = NormalizeAngle(0.0f);
        lensPhaseY = NormalizeAngle(0.0f);
        if (lensRadiusTarget > 0.0f)
            lensMesh = new StageSceneMesh(17, 17);
        break;
    case 0x20f:
        SeekStageScriptMarker(0, ReadScriptInt(0));
        break;
    case 0x210:
    {
        const unsigned int value = static_cast<unsigned int>(ReadScriptInt(0));
        EnemyStage().mode = (EnemyStage().mode & ~1u) | (value & 1);
        break;
    }
    case 0x211:
    case 0x218:
        update = g_ScriptActorUpdates[ReadScriptInt(0)];
        *reinterpret_cast<int *>(unknown28c0) = instruction->opcode == 0x218 ? 1 : 0;
        break;
    case 0x212:
        *reinterpret_cast<EnemyPhoto::ActorCallback *>(unknown28c0 + 4) = g_ScriptActorHooks[ReadScriptInt(0)];
        break;
    case 0x213:
        contact = g_ScriptActorContacts[ReadScriptInt(0)];
        break;
    case 0x216:
        g_ScriptActorUpdates[ReadScriptInt(0)](this);
        break;
    case 0x217:
    {
        const int points = ReadScriptInt(0);
        AddPhotoScore(points);
        QueueEnemyScorePopup(points, &world.position);
        break;
    }
    case 0x258:
    {
        BulletSpawnPattern &pattern = bulletPatterns[ReadScriptInt(0)];
        pattern.position.x = ReadScriptFloat(1);
        pattern.position.y = ReadScriptFloat(2);
        pattern.position.z = ReadScriptFloat(3);
        SecondaryValue width;
        width.real = ReadScriptFloat(4);
        pattern.unknown1d4[0] = width.bits;
        break;
    }
    case 0x259:
    {
        BulletSpawnPattern &pattern = bulletPatterns[ReadScriptInt(0)];
        for (int i = 0; i < 5; ++i)
            pattern.unknown1d4[4 + i] = ReadScriptInt(1 + i);
        break;
    }
    case 0x25a:
    {
        ScriptLineLaser config = {};
        const int slot = ReadScriptInt(0);
        const BulletSpawnPattern &pattern = bulletPatterns[slot];
        memcpy(config.transforms, pattern.transforms, sizeof(config.transforms));
        config.origin = LaserPatternOrigin(*this, slot);
        config.type = pattern.type;
        config.color = pattern.color;
        config.angle = NormalizeAngle(pattern.angle);
        config.speed = pattern.speed1;
        config.flags |= 1;
        config.length = pattern.position.x;
        config.initialLength = pattern.position.y;
        config.extraLength = pattern.position.z;
        config.width = RepresentedFloat(pattern.unknown1d4[0]);
        config.spawnSound = pattern.spawnSound;
        config.reflectionSound = pattern.transformSound;
        config.originOffset = pattern.spawnRadius;
        CreateLaser(0, &config);
        break;
    }
    case 0x25b:
    {
        ScriptInfiniteLaser config = {};
        const int slot = ReadScriptInt(0);
        const BulletSpawnPattern &pattern = bulletPatterns[slot];
        memcpy(config.transforms, pattern.transforms, sizeof(config.transforms));
        config.origin = LaserPatternOrigin(*this, slot);
        config.type = pattern.type;
        config.color = pattern.color;
        config.angle = NormalizeAngle(pattern.angle);
        config.speed = pattern.speed1;
        config.length = pattern.position.x;
        config.lengthCap = pattern.position.y;
        config.width = RepresentedFloat(pattern.unknown1d4[0]);
        config.delayFrames = pattern.unknown1d4[4];
        config.growFrames = pattern.unknown1d4[5];
        config.activeFrames = pattern.unknown1d4[6];
        config.fadeFrames = pattern.unknown1d4[7];
        config.flags = pattern.unknown1d4[8] | 2u;
        config.spawnSound = pattern.spawnSound;
        config.reflectionSound = pattern.transformSound;
        config.originOffset = pattern.spawnRadius;
        config.id = ReadScriptInt(1);
        CreateLaser(1, &config);
        break;
    }
    case 0x25c:
    case 0x25d:
    {
        LaserDataCaptureView *laser = FindScriptLaser(0, ReadScriptInt(0));
        const CameraVector value = {ReadScriptFloat(1), ReadScriptFloat(2), 0.0f};
        if (laser)
        {
            if (instruction->opcode == 0x25c)
                LaserOrigin(laser) = value;
            else
                InfiniteConfiguration(laser).velocity = value;
        }
        break;
    }
    case 0x25e:
    case 0x25f:
    case 0x260:
    case 0x261:
    {
        LaserDataCaptureView *laser = FindScriptLaser(0, ReadScriptInt(0));
        if (laser)
        {
            float *value;
            switch (instruction->opcode)
            {
            case 0x25e: value = reinterpret_cast<float *>(reinterpret_cast<unsigned char *>(laser) + 0x74); break;
            case 0x25f: value = reinterpret_cast<float *>(reinterpret_cast<unsigned char *>(laser) + 0x70); break;
            case 0x260: value = reinterpret_cast<float *>(reinterpret_cast<unsigned char *>(laser) + 0x68); break;
            default: value = &InfiniteConfiguration(laser).angularVelocity; break;
            }
            *value = ReadScriptFloat(1);
        }
        break;
    }
    case 0x262:
        while (LaserDataCaptureView *laser = FindScriptLaser(0, ReadScriptInt(0)))
        {
            TransitionScriptLaser(laser);
            laser->id = 0;
        }
        break;
    case 0x263:
    {
        ScriptCurvedLaser config = {};
        const int slot = ReadScriptInt(0);
        const BulletSpawnPattern &pattern = bulletPatterns[slot];
        memcpy(config.transforms, pattern.transforms, sizeof(config.transforms));
        config.origin = LaserPatternOrigin(*this, slot);
        config.type = pattern.type;
        config.color = pattern.color;
        config.angle = NormalizeAngle(pattern.angle);
        config.speed = pattern.speed1;
        config.flags |= 1;
        config.width = RepresentedFloat(pattern.unknown1d4[0]);
        config.pointCount = pattern.unknown1d4[4];
        config.originOffset = pattern.spawnRadius;
        config.sound = pattern.spawnSound;
        config.reflectionSound = pattern.transformSound;
        CreateLaser(2, &config);
        break;
    }
    case 0x264:
    {
        // Only X and Y are operands; the native call's unused Z word is a stack residue.
        const BulletVectorView size = {ReadScriptFloat(0), ReadScriptFloat(1), 0.0f};
        const EnemyVmGeometry *vm = reinterpret_cast<const EnemyVmGeometry *>(ResolveAnimationVmId(attachments[0]));
        CancelBulletsInRectangle(reinterpret_cast<const BulletVectorView *>(&world.position), &size, vm->angle);
        break;
    }
    }
    return 0;
}
