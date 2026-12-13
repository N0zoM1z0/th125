#include "PhotoEnemyState.hpp"
#include "EnemyActorTween.hpp"
#include "PlayerCameraUpdate.hpp"
#include "MainRuntime.hpp"
#include "AngleMath.hpp"
#include "AnimationVmPlacement.hpp"
#include "AnimationVmActions.hpp"
#include "BulletUpdate.hpp"
#include "LaserPlayerContact.hpp"
#include "PlayerPhotoEffects.hpp"
#include "StageSceneMeshGeometry.hpp"
#include "StageTimerAdd.hpp"
#include "StageTween.hpp"
#include <math.h>

namespace EnemyPhoto
{
struct ActorPose
{
    CameraVector position, velocity;
    float speed, angle, distance, radialSpeed, tilt, stretch;
    unsigned int flags;

    void AdvanceVelocity();
    void Integrate();
};
typedef int (__fastcall *ActorCallback)(PhotoEnemyMovement *);

struct PhotoEnemyMovement
{
    ActorPose previous, world, base, offset;
    unsigned char unknown0d0[8];
    float contactWidth, contactHeight;
    AnimationVmId attachments[14];
    unsigned char unknown118[8];
    CameraVector attachmentOffsets[14];
    unsigned char unknown1c8[0x1e0 - 0x1c8];
    int attachmentParents[14];
    unsigned char unknown218[0x22c - 0x218];
    int motionScriptBase, motionDirection;
    unsigned char unknown234[0x26c - 0x234];
    StageTimerView scriptTime, localTime;
    unsigned char unknown294[0x2a0 - 0x294];
    StageVectorTween basePosition, offsetPosition;
    ActorPairTween baseAngleSpeed, offsetAngleSpeed, baseDistance, offsetDistance;
    unsigned char unknown428[0x2760 - 0x428];
    float visibleWidth, visibleHeight;
    float clampX, clampY, clampWidth, clampHeight;
    unsigned char unknown2778[0x2790 - 0x2778];
    unsigned int secondaryFlags;
    unsigned char unknown2794[0x27c0 - 0x2794];
    StageTimerView contactTimer, contactCooldown;
    AnimationVmId statusEffect;
    StageTimerView statusTime;
    int statusDuration;
    unsigned int flags;
    unsigned char unknown2808[0x2898 - 0x2808];
    PhotoEnemy *actor;
    StageSceneMesh *lensMesh;
    float lensRadiusTarget, lensRadius;
    unsigned int lensColor;
    float lensPhaseX, lensPhaseY;
    unsigned char unknown28b4[8];
    ActorCallback update;
    unsigned char unknown28c0[8];
    ActorCallback contact;

    void ComposePosition();
};

typedef char ActorPoseLayout[(sizeof(ActorPose) == 0x34 && offsetof(ActorPose, flags) == 0x30) ? 1 : -1];
typedef char ActorMotionLayout[(offsetof(PhotoEnemyMovement, world) == 0x34 &&
    offsetof(PhotoEnemyMovement, attachments) == 0xe0 && offsetof(PhotoEnemyMovement, basePosition) == 0x2a0 &&
    offsetof(PhotoEnemyMovement, visibleWidth) == 0x2760 && offsetof(PhotoEnemyMovement, flags) == 0x2804 &&
    offsetof(PhotoEnemyMovement, actor) == 0x2898 && offsetof(PhotoEnemyMovement, contact) == 0x28c8) ? 1 : -1];

struct ActorPlanarVector : CameraVector
{
    void FromPolar(float angle, float magnitude);
};
float __stdcall EnemyAngleDifference(float angle, float axis);
void __stdcall QuantizeEnemyPosition(CameraVector *position);
int __stdcall RunEnemyScriptContexts(PhotoEnemy *self, float frame);
int __stdcall FinishShotEnemy(PhotoEnemy *self);
const char *__stdcall SelectEnemyInterrupt(PhotoEnemy *self);
float __stdcall GetEnemyVelocityAngle(const CameraVector *velocity);
extern "C" CameraVector *__stdcall D3DXVec3Normalize(CameraVector *out, const CameraVector *in);

static inline CameraVector Add(const CameraVector &a, const CameraVector &b)
{
    CameraVector out = {a.x + b.x, a.y + b.y, a.z + b.z};
    return out;
}
static inline CameraVector Difference(const CameraVector &a, const CameraVector &b)
{
    CameraVector out = {a.x - b.x, a.y - b.y, a.z - b.z};
    return out;
}

static __forceinline ActorPair AddPair(const ActorPair &lhs, const ActorPair &rhs)
{
    ActorPair result;
    result.x = lhs.x + rhs.x;
    result.y = lhs.y + rhs.y;
    return result;
}
static __forceinline ActorPair SubtractPair(const ActorPair &lhs, const ActorPair &rhs)
{
    ActorPair result;
    result.x = lhs.x - rhs.x;
    result.y = lhs.y - rhs.y;
    return result;
}
static __forceinline ActorPair ScalePair(const ActorPair &value, float scale)
{
    ActorPair result;
    result.x = scale * value.x;
    result.y = scale * value.y;
    return result;
}
float ActorPairTween::Factor()
{
    float progress = time.fraction / duration;
    unsigned int curve = static_cast<unsigned int>(mode) - 1;
    return curve <= 15 ? EvaluateStageEasing(curve, progress) : progress;
}

inline void SetPairTweenTime(StageTimerView *clock, int frame)
{
    if (!(clock->flags & 1))
    {
        clock->fraction = 0.0f;
        clock->current = 0;
        clock->previous = -999999;
        clock->scale = &g_AnimationTimeScale;
        clock->flags |= 1;
    }
    clock->current = frame;
    clock->previous = static_cast<int>(static_cast<unsigned int>(frame) - 1);
    clock->fraction = static_cast<float>(frame);
}

ActorPair ActorPairTween::Step()
{
    int end = duration;
    if (end > 0)
    {
        AdvanceStageTimer(&time);
        end = duration;
        if (time.current >= end)
        {
            SetPairTweenTime(&time, duration);
            duration = 0;
            if (mode != 7)
                return target;
            return initial;
        }
    }
    if (mode == 7)
    {
        ActorPair previous = initial;
        ActorPair next = AddPair(target, previous);
        initial = next;
        return next;
    }
    if (mode == 17)
    {
        ActorPair previous = initial;
        ActorPair next;
        next.x = secondControl.x + previous.x;
        next.y = previous.y + secondControl.y;
        initial = next;
        secondControl = AddPair(secondControl, target);
        return next;
    }
    if (mode == 8)
    {
        float progress = time.fraction / end;
        float a = static_cast<float>((2.0 * progress + 1.0) * ((progress - 1.0) * (progress - 1.0)));
        float b = static_cast<float>((3.0 - 2.0 * progress) * (progress * progress));
        float c = static_cast<float>((1.0 - progress) * (1.0 - progress) * progress);
        float d = static_cast<float>((progress - 1.0) * progress * progress);
        return AddPair(AddPair(AddPair(ScalePair(initial, a), ScalePair(target, b)),
            ScalePair(firstControl, c)), ScalePair(secondControl, d));
    }
    const float factor = Factor();
    const ActorPair delta = SubtractPair(target, initial);
    const ActorPair scaled = ScalePair(delta, factor);
    ActorPair result;
    result.x = scaled.x + initial.x;
    result.y = initial.y + scaled.y;
    return result;
}

float __stdcall EnemyAngleDifference(float angle, float axis)
{
    const double pi = static_cast<double>(3.1415927f);
    const double full = static_cast<double>(6.2831855f);
    if (angle - axis > pi) return static_cast<float>(angle - (axis + full));
    if (axis - angle > pi) return static_cast<float>(angle - (axis - full));
    return angle - axis;
}

void __stdcall QuantizeEnemyPosition(CameraVector *position)
{
    float scaled = static_cast<float>(position->x * 100.0);
    position->x = static_cast<float>(floor(scaled)) / 100.0;
    scaled = static_cast<float>(position->y * 100.0);
    position->y = static_cast<float>(floor(scaled)) / 100.0;
}

void ActorPose::AdvanceVelocity()
{
    if (!(flags & 1))
    {
        reinterpret_cast<ActorPlanarVector &>(velocity).FromPolar(angle, static_cast<float>(speed * g_AnimationTimeScale));
        velocity.z = 0.0f;
    }
    else
    {
        distance = radialSpeed * g_AnimationTimeScale + distance;
        angle = NormalizeAngle(NormalizeAngle(speed * g_AnimationTimeScale + angle));
    }
}

void ActorPose::Integrate()
{
    if (!(flags & 1))
    {
        position.x += velocity.x;
        position.y += velocity.y;
        position.z += velocity.z;
        QuantizeEnemyPosition(&position);
        return;
    }
    ActorPlanarVector displacement;
    const float radius = distance;
    if (!(flags & 2)) displacement.FromPolar(angle, radius);
    else
    {
        ActorPlanarVector axisOffset;
        axisOffset.FromPolar(NormalizeAngle(NormalizeAngle(EnemyAngleDifference(angle, tilt))), radius);
        axisOffset.x = stretch * axisOffset.x;
        RotatePhotoVector(&displacement, &axisOffset, tilt);
    }
    CameraVector result = {displacement.x + velocity.x, displacement.y + velocity.y,
        static_cast<float>(velocity.z + 0.0)};
    position = result;
    QuantizeEnemyPosition(&position);
}

void PhotoEnemyMovement::ComposePosition()
{
    world.velocity = Difference(Add(offset.position, base.position), world.position);
    world.Integrate();
    if (flags & 0x20000)
    {
        if (world.position.x < clampX - clampWidth * 0.5)
            world.position.x = static_cast<float>(clampX - clampWidth * 0.5);
        else if (clampX + clampWidth * 0.5 < world.position.x)
            world.position.x = static_cast<float>(clampX + clampWidth * 0.5);
        if (world.position.y < clampY - clampHeight * 0.5)
            world.position.y = static_cast<float>(clampY - clampHeight * 0.5);
        else if (clampY + clampHeight * 0.5 < world.position.y)
            world.position.y = static_cast<float>(clampY + clampHeight * 0.5);
        base.position = Difference(world.position, offset.position);
    }
}

struct ActorAnimationView
{
    unsigned char unknown000[0x2c];
    float angle;
    unsigned char unknown030[0x60 - 0x30];
    float width, height;
};
static inline ActorAnimationView &ActorAnimation(AnimationVmView *vm)
{
    return reinterpret_cast<ActorAnimationView &>(*vm);
}
static inline void SetActorScreenPosition(CreatedAnimationVmView *vm, const CameraVector &position)
{
    vm->position.x = static_cast<float>(position.x + 128.0 + 192.0);
    vm->position.y = static_cast<float>(position.y + 16.0);
    vm->position.z = position.z;
}

static __forceinline void UpdateActorLens(PhotoEnemyMovement *move)
{
    StageSceneMesh *mesh = move->lensMesh;
    const float originalRadius = move->lensRadius;
    float phaseX = move->lensPhaseX, phaseY = move->lensPhaseY;
    CameraVector *samples = mesh->positions;
    const int *menu = reinterpret_cast<const int *>(g_SceneTaskOwner4B6780);
    const float ripple = menu[0x38 / sizeof(int)] == 0x6f ? 1.0f : 8.0f;
    if (move->lensRadius < move->lensRadiusTarget)
        move->lensRadius = static_cast<float>(g_AnimationTimeScale * 2.0 + move->lensRadius);
    unsigned char alpha = 255;
    if (move->lensRadius < 32.0f) alpha = 0;
    else if (move->lensRadius < 64.0f)
        alpha = static_cast<unsigned char>(static_cast<int>((move->lensRadius - 32.0) * 255.0 * 0.03125));

    const CameraVector origin = move->world.position;
    float diameter = static_cast<float>(originalRadius * 2.0 + 40.0);
    ResetStageSceneMesh(mesh, static_cast<float>(origin.x - originalRadius - 20.0),
        static_cast<float>(origin.y - originalRadius - 20.0), diameter, diameter);
    CameraVector center = {static_cast<float>(move->world.position.x + 128.0 + 192.0),
        static_cast<float>(move->world.position.y + 16.0), move->world.position.z};
    StageSceneMeshVertex *vertex = move->lensMesh->vertices;
    for (int row = 0; row < move->lensMesh->rows; ++row)
        for (int column = 0; column < move->lensMesh->columns; ++column, ++samples, ++vertex)
        {
            CameraVector displacement = Difference(*samples, center);
            float squared = displacement.x * displacement.x + displacement.y * displacement.y;
            float remaining = originalRadius * originalRadius - squared;
            unsigned char *channels = reinterpret_cast<unsigned char *>(&vertex->color);
            if (remaining < 0.0f) channels[3] = 0;
            else
            {
                float factor = remaining / (originalRadius * originalRadius);
                vertex->color = move->lensColor;
                channels[2] = static_cast<unsigned char>(static_cast<int>(255.0 - factor * (255 - channels[2])));
                menu = reinterpret_cast<const int *>(g_SceneTaskOwner4B6780);
                channels[1] = static_cast<unsigned char>(static_cast<int>(255.0 - (255 - channels[1]) * factor));
                channels[0] = static_cast<unsigned char>(static_cast<int>(255.0 - (255 - channels[0]) * factor));
                float scale;
                if (menu[0x38 / sizeof(int)] == 0x6f)
                {
                    channels[3] = static_cast<unsigned char>(static_cast<int>(alpha * factor));
                    scale = factor * 4.0f;
                }
                else
                {
                    channels[3] = 255;
                    scale = factor * 32.0f;
                }
                D3DXVec3Normalize(&displacement, &displacement);
                displacement.x *= scale;
                displacement.y *= scale;
                displacement.z *= scale;
                displacement.x = static_cast<float>(sin(phaseX)) * factor * ripple + displacement.x;
                displacement.y = static_cast<float>(sin(phaseY)) * factor * ripple + displacement.y;
                vertex->position.x += displacement.x;
                vertex->position.y = displacement.y + vertex->position.y;
                vertex->position.z = 0.0f;
                samples->z = 0.0f;
            }
            phaseX = NormalizeAngle(static_cast<float>(phaseX + static_cast<double>(0.09817477f)));
            phaseY = NormalizeAngle(static_cast<float>(phaseY - static_cast<double>(0.049087387f)));
            if (samples->x <= 128.0f) vertex->position.x = samples->x = 129.0f;
            else if (samples->x >= 512.0f) vertex->position.x = samples->x = 511.0f;
            if (samples->y <= 16.0f) vertex->position.y = samples->y = 17.0f;
            else if (samples->y >= 464.0) vertex->position.y = samples->y = 463.0f;
            vertex->u = static_cast<float>(samples->x / 640.0);
            vertex->v = static_cast<float>(samples->y / 480.0);
            if (vertex->u < 0.0f) vertex->u = 0.0f;
            if (vertex->v < 0.0f) vertex->v = 0.0f;
        }
    // Round each time-scaled increment before adding it to the phase.
    const float phaseStepX = static_cast<float>(g_AnimationTimeScale * static_cast<double>(0.19634955f));
    move->lensPhaseX = NormalizeAngle(phaseStepX + move->lensPhaseX);
    const float phaseStepY = static_cast<float>(g_AnimationTimeScale * static_cast<double>(0.09817477f));
    move->lensPhaseY = NormalizeAngle(phaseStepY + move->lensPhaseY);
}

static __forceinline void AdvanceActorTimers(StageTimerView &age, StageTimerView &script)
{
    age.previous = age.current;
    if (static_cast<double>(0.99f) < *age.scale && *age.scale < 1.01f)
    {
        ++age.current;
        age.fraction = static_cast<float>(age.fraction + 1.0);
    }
    else
    {
        age.fraction = *age.scale + age.fraction;
        age.current = static_cast<int>(age.fraction);
    }
    script.previous = script.current;
    if (static_cast<double>(0.99f) < *script.scale && *script.scale < 1.01f)
    {
        ++script.current;
        script.fraction = static_cast<float>(1.0 + script.fraction);
    }
    else
    {
        script.fraction = *script.scale + script.fraction;
        script.current = static_cast<int>(script.fraction);
    }
}
}

int __stdcall TickPhotoEnemyMotion(EnemyPhoto::PhotoEnemyMovement *move)
{
    using namespace EnemyPhoto;
    if (move->flags & 0x40000) return 0;
    move->flags |= 0x40000;
    move->previous = move->world;

    if (move->baseAngleSpeed.duration)
    {
        const ActorPair pair = move->baseAngleSpeed.Step();
        if (!(move->base.flags & 3)) move->base.angle = NormalizeAngle(NormalizeAngle(pair.x));
        move->base.speed = pair.y;
    }
    if (move->baseDistance.duration)
    {
        const ActorPair pair = move->baseDistance.Step();
        move->base.distance = pair.x;
        move->base.radialSpeed = pair.y;
    }
    if (move->offsetAngleSpeed.duration)
    {
        const ActorPair pair = move->offsetAngleSpeed.Step();
        if (!(move->offset.flags & 1)) move->offset.angle = NormalizeAngle(NormalizeAngle(pair.x));
        move->offset.speed = pair.y;
    }
    if (move->offsetDistance.duration)
    {
        const ActorPair pair = move->offsetDistance.Step();
        move->offset.distance = pair.x;
        move->offset.radialSpeed = pair.y;
    }
    if (move->basePosition.duration)
        move->base.velocity = Difference(StepStageVectorTween(&move->basePosition), move->base.position);
    else move->base.AdvanceVelocity();
    if (move->offsetPosition.duration)
        move->offset.velocity = Difference(StepStageVectorTween(&move->offsetPosition), move->offset.position);
    else move->offset.AdvanceVelocity();
    move->base.Integrate();
    if (move->flags & 0x4000000)
    {
        const CameraVector &camera = *reinterpret_cast<const CameraVector *>(reinterpret_cast<const unsigned char *>(&g_MainRuntime) + 0x2f4);
        move->offset.position = Add(camera, move->offset.position);
    }
    move->offset.Integrate();
    move->ComposePosition();

    AnimationVmId &mainId = move->attachments[0];
    AnimationVmView *vm = FindAnimationVm(g_AnimationManager, mainId);
    if (vm)
    {
        CreatedAnimationVmView *drawing = reinterpret_cast<CreatedAnimationVmView *>(vm);
        float w = static_cast<float>(ActorAnimation(vm).height * drawing->scale040[1]);
        float h = static_cast<float>(ActorAnimation(vm).width * drawing->scale040[0]);
        move->visibleWidth = static_cast<float>(fabs(w));
        move->visibleHeight = static_cast<float>(fabs(h));
    }
    else mainId.value = 0;
    const CameraVector &position = move->world.position;
    double half = move->visibleWidth * 0.5;
    if (position.x + half < -192.0 || 192.0 < position.x - half)
    {
        if ((move->flags & 0x10000) && !(move->flags & 4)) return -1;
    }
    else
    {
        half = move->visibleHeight * 0.5;
        if (position.y + half < 0.0 || 448.0 < position.y - half)
        {
            if ((move->flags & 0x10000) && !(move->flags & 8)) return -1;
        }
        else move->flags |= 0x10000;
    }

    if (RunEnemyScriptContexts(move->actor, *move->scriptTime.scale)) return -1;
    if (move->update && move->update(move)) return -1;
    if ((move->secondaryFlags & 2) && FinishShotEnemy(move->actor)) return 1;
    if (const char *restart = SelectEnemyInterrupt(move->actor))
    {
        SetStageTimer(&move->scriptTime, 0);
        move->actor->FreeScriptAllocations();
        move->actor->ResetScriptState();
        PhotoEnemy *actor = move->actor;
        actor->current->instruction = FindSecondarySubroutine(actor->program, restart);
        actor->current->time = 0.0f;
    }

    if (!(move->flags & 0x22) && move->contactCooldown.current <= 0 && !(move->flags & 0x4000000))
    {
        if (move->contact) move->contact(move);
        else if (!(move->flags & 0x4000))
            CheckBulletCircle(reinterpret_cast<const BulletVectorView *>(&position), static_cast<float>(move->contactWidth * 0.5));
        else
        {
            AnimationVmView *main = ResolveAnimationVmId(mainId);
            CameraVector offset = {0.0f, static_cast<float>(move->contactHeight * 0.5), 0.0f};
            RotatePhotoVector(&offset, &offset,
                NormalizeAngle(static_cast<float>(ActorAnimation(main).angle + static_cast<double>(1.5707964f))));
            offset = Add(position, offset);
            ClassifyLaserPlayerContact(&offset, ActorAnimation(main).angle, move->contactWidth, move->contactHeight);
        }
    }

    if (!(g_SceneController->flags & 2))
    {
        if (move->flags & 0x100000)
        {
            int direction = 0;
            if (move->world.velocity.x < -static_cast<double>(0.03f)) direction = -1;
            else if (move->world.velocity.x > static_cast<double>(0.03f)) direction = 1;
            if (move->motionDirection != direction)
            {
                int script = 0;
                switch (move->motionDirection)
                {
                case -1: script = direction == 0 ? 3 : 2; break;
                case 0: script = direction == -1 ? 1 : 2; break;
                case 1: script = direction == 0 ? 4 : 1; break;
                }
                AnimationDocumentView *document = reinterpret_cast<CreatedAnimationVmView *>(ResolveAnimationVmId(mainId))->document;
                CameraVector origin = reinterpret_cast<CreatedAnimationVmView *>(ResolveAnimationVmId(mainId))->origin;
                move->motionDirection = direction;
                RetireAnimationVmById(mainId);
                mainId.value = 0;
                script += move->motionScriptBase;
                if (g_MainRuntime.flags & 0x8000)
                {
                    EnterCriticalSection(&g_MainRuntime.criticalSections[9]);
                    ++g_MainRuntime.criticalDepth[9];
                }
                ++reinterpret_cast<AnimationCreationDocumentView *>(document)->creationCount;
                CreatedAnimationVmView *created = AllocateAnimationVm();
                created->flags2 |= 2;
                created->position = origin;
                created->layer = 8;
                InitializePositionedDocumentAnimation(created, document, script, &origin);
                AnimationVmId id = AppendActiveAnimation(created);
                if (g_MainRuntime.flags & 0x8000)
                {
                    LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
                    --g_MainRuntime.criticalDepth[9];
                }
                mainId = id;
            }
        }
        if (!FindAnimationVm(g_AnimationManager, mainId)) mainId.value = 0;
        else if (ResolveAnimationVmId(mainId)->flags & 0x40000000)
        {
            float direction = GetEnemyVelocityAngle(&move->world.velocity);
            AnimationVmView *main = ResolveAnimationVmId(mainId);
            main->flags |= 4;
            ActorAnimation(main).angle = direction;
        }
    }

    AnimationManagerView *animations = g_AnimationManager;
    if (!(move->flags & 0x4000000))
    {
        for (int slot = 0; slot != 14; ++slot)
        {
            AnimationVmView *vm = FindAnimationVm(g_AnimationManager, move->attachments[slot]);
            if (!vm) move->attachments[slot].value = 0;
            else
            {
                CameraVector origin = Add(move->attachmentOffsets[slot], position);
                int parent = move->attachmentParents[slot];
                if (parent >= 0)
                {
                    AnimationVmView *parentVm = FindAnimationVm(g_AnimationManager, move->attachments[parent]);
                    if (!parentVm) move->attachments[parent].value = 0;
                    origin = Add(origin, reinterpret_cast<CreatedAnimationVmView *>(parentVm)->origin);
                }
                SetActorScreenPosition(reinterpret_cast<CreatedAnimationVmView *>(vm), origin);
                if (vm->flags & 0x40000000)
                {
                    ActorAnimation(vm).angle = move->world.angle;
                    vm->flags |= 4;
                }
            }
        }
        animations = g_AnimationManager;
    }
    else
    {
        for (int slot = 0; slot != 14; ++slot)
        {
            AnimationVmView *vm = FindAnimationVm(animations, move->attachments[slot]);
            if (vm) reinterpret_cast<CreatedAnimationVmView *>(vm)->position = position;
        }
    }

    if (move->statusTime.current > 0) AddStageTimer(&move->statusTime, -1.0f);
    if (!FindAnimationVm(animations, move->statusEffect)) move->statusEffect.value = 0;
    else
    {
        CreatedAnimationVmView *effect = reinterpret_cast<CreatedAnimationVmView *>(FindAnimationVm(animations, move->statusEffect));
        if (move->statusTime.current > 0)
        {
            SetActorScreenPosition(effect, position);
            effect->flags |= 8;
            float scale = static_cast<float>((move->statusTime.fraction / move->statusDuration) * 2.0);
            effect->scale040[0] = effect->scale040[1] = scale;
        }
        else
        {
            RetireAnimationVmById(move->statusEffect);
            move->statusEffect.value = 0;
        }
    }
    if (move->lensMesh) UpdateActorLens(move);
    if (move->contactTimer.current > 0) AddStageTimer(&move->contactTimer, -1.0f);
    if (move->contactCooldown.current > 0) AddStageTimer(&move->contactCooldown, -1.0f);
    AdvanceActorTimers(move->localTime, move->scriptTime);
    return 0;
}
