#include "PhotoEnemyCapture.hpp"
#include "PhotoEnemyState.hpp"
#include "PlayerCameraUpdate.hpp"
#include "MainRuntime.hpp"
#include "BulletCancel.hpp"
#include "BulletReward.hpp"
#include "BulletSoundQueue.hpp"
#include "Random.hpp"
#include "SecondaryProgram.hpp"
#include "StageTween.hpp"
#include <stdlib.h>

namespace EnemyPhoto
{
struct PhotoEnemyManager
{
    unsigned char unknown000[0x78];
    AnimationDocumentView *captureDocuments[4];
    StageTimerView time;
    unsigned char unknown09c[4];
    PhotoEnemyLink *head;
};
typedef char PhotoEnemyManagerLayout[(offsetof(PhotoEnemyManager, time) == 0x88 &&
    offsetof(PhotoEnemyManager, head) == 0xa0) ? 1 : -1];

void PhotoEnemy::FreeScriptAllocations()
{
    for (PhotoEnemyScriptAllocation *item = scriptAllocations; item; )
    {
        PhotoEnemyScriptAllocation *next = item->next;
        free(item->data);
        free(item);
        item = next;
    }
}

void PhotoEnemy::ResetScriptState()
{
    calls[8].flags &= ~1u;
    SecondaryVm &context = root;
    context.time = 0.0f;
    context.instruction = 0;
    context.owner = reinterpret_cast<SecondaryManager *>(this);
    context.id = -1;
    calls[0].context = 0;
    calls[1].context = 0;
    calls[2].context = 0;
    calls[3].context = 0;
    calls[4].context = 0;
    calls[5].context = 0;
    calls[6].context = 0;
    calls[7].context = 0;
    calls[8].context = 0;
    SecondaryVm *base = &root;
    current = base;
    scriptBase = base;
    scriptAllocations = 0;
    unknown11b8 = 0;
}

static __forceinline PhotoEnemyMovement *PhotoEnemyMotion(PhotoEnemy *enemy)
{
    return reinterpret_cast<PhotoEnemyMovement *>(reinterpret_cast<unsigned char *>(enemy) + 0x11c0);
}

static __forceinline void SpawnPhotoCaptureAnimation(AnimationDocumentView *document,
    int script, const CameraVector *position)
{
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[9]);
        ++g_MainRuntime.criticalDepth[9];
    }
    ++reinterpret_cast<AnimationCreationDocumentView *>(document)->creationCount;
    CreatedAnimationVmView *vm = AllocateAnimationVm();
    vm->flags2 |= 2;
    vm->layer = 4;
    if (!position)
    {
        CameraVector origin;
        origin.x = 0.0f;
        origin.y = 0.0f;
        origin.z = 0.0f;
        vm->position = origin;
    }
    else
    {
        vm->position.x = position->x + 128.0 + 192.0;
        vm->position.y = position->y + 16.0;
        vm->position.z = position->z;
    }
    InitializeDocumentAnimation(vm, document, script);
    AppendActiveAnimation(vm);
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }
}

void MarkPhotoEnemiesRemoved()
{
    PhotoEnemyManager *manager = reinterpret_cast<PhotoEnemyManager *>(g_PlayerCameraEnemies);
    StageTimerView &timer = manager->time;
    PhotoEnemyLink *link = manager->head;
    if (link) do
    {
        PhotoEnemyLink *next = link->next;
        PhotoEnemy *enemy = link->enemy;
        const unsigned int flags = enemy->flags;
        if ((!(flags & 0xa0) && !(flags & 0xc00400)) || (flags & 0x100))
        {
            const int script = enemy->captureAnimation;
            if (script >= 0)
            {
                PhotoEnemyManager *live = reinterpret_cast<PhotoEnemyManager *>(g_PlayerCameraEnemies);
                SpawnPhotoCaptureAnimation(live->captureDocuments[enemy->captureDocument], script, &enemy->position);
            }
            enemy->flags |= 0x2000000u;
        }
        link = next;
    } while (link);
    AdvanceStageTimer(&timer);
}

int __stdcall FinishShotEnemy(PhotoEnemy *enemy)
{
    if (enemy->captureSound >= 0)
        PlayPositionedBulletSound(enemy->captureSound, enemy->position.x);
    const int script = enemy->captureAnimation;
    if (script >= 0)
    {
        PhotoEnemyManager *manager = reinterpret_cast<PhotoEnemyManager *>(g_PlayerCameraEnemies);
        SpawnPhotoCaptureAnimation(manager->captureDocuments[enemy->captureDocument], script, &enemy->position);
    }
    ShotRewardBurst &rewards = enemy->shotRewards;
    const CameraVector &position = enemy->position;
    if (rewards.centerDrop)
        SpawnBulletReward(reinterpret_cast<const BulletVectorView *>(&position), -1);
    rewards.Scatter(position);
    rewards.centerDrop = 0;
    if (enemy->onShotFinished)
        enemy->onShotFinished(enemy);
    return 1;
}
}

using namespace EnemyPhoto;

// This is the capture reward's own planar-math entry, not the bullet one.
struct PhotoRewardOffset : BulletVectorView
{
    void FromAngleMagnitude(float angle, float magnitude);
};

int __stdcall ClearEnemiesInPhoto(const CameraVector *center, const CameraVector *extent, float angle)
{
    PhotoEnemyManager *manager = reinterpret_cast<PhotoEnemyManager *>(g_PlayerCameraEnemies);
    int count = 0;
    for (PhotoEnemyLink *link = manager->head; link; )
    {
        PhotoEnemyLink *next = link->next;
        PhotoEnemy *enemy = link->enemy;
        const unsigned int flags = enemy->flags;
        if (flags & 0x1000000)
        {
            link = next;
            continue;
        }
        const unsigned int suppressCaptureAnimation = (flags >> 5) & 1;
        if ((suppressCaptureAnimation || (flags & 0x80) || (flags & 0xc03400)) &&
            (!(flags & 0x100) || (flags & 0x1000)))
        {
            link = next;
            continue;
        }
        const CameraVector *position = &enemy->position;
        if (!CheckRotatedCaptureCircle(center->x, center->y, extent->x, extent->y,
            angle, position->x, position->y, enemy->radius))
        {
            link = next;
            continue;
        }
        int script = enemy->captureAnimation;
        if (script >= 0 && !suppressCaptureAnimation)
        {
            PhotoEnemyManager *live = reinterpret_cast<PhotoEnemyManager *>(g_PlayerCameraEnemies);
            SpawnPhotoCaptureAnimation(live->captureDocuments[enemy->captureDocument], script, position);
        }
        if (enemy->captureScript)
        {
            SetStageTimer(&manager->time, 0);
            enemy->FreeScriptAllocations();
            enemy->ResetScriptState();
            enemy->current->instruction = FindSecondarySubroutine(enemy->program, enemy->captureScript);
            enemy->current->time = 0.0f;
            enemy->captureScript = 0;
        }
        else enemy->flags |= 0x2000000u;
        ++count;

        const float &radius = enemy->dropRadius;
        for (int item = 0; item < static_cast<int>(radius) * radius * (1.0 / 256.0); ++item)
        {
            const float distance = static_cast<float>(static_cast<float>(NextRandom32(&g_TextRandomState)) / 4294967296.0);
            const float phase = static_cast<float>(static_cast<float>(NextRandom32(&g_TextRandomState)) / 2147483648.0 - 1.0);
            PhotoRewardOffset reward;
            reward.FromAngleMagnitude(static_cast<float>(phase * static_cast<double>(3.1415927f)),
                static_cast<float>(radius * distance * 0.5));
            reward.x = position->x + reward.x;
            reward.y = position->y + reward.y;
            reward.z = 0.0f;
            SpawnBulletReward(&reward, -1);
        }
        link = next;
    }
    return count;
}

int __stdcall FinishEnemyPhotoCapture(PlayerCameraEnemyManagerView *manager)
{
    PhotoEnemyManager *enemies = reinterpret_cast<PhotoEnemyManager *>(manager);
    for (PhotoEnemyLink *link = enemies->head; link; )
    {
        PhotoEnemyLink *next = link->next;
        if ((link->enemy->flags & 0x2000000u) || TickPhotoEnemyMotion(PhotoEnemyMotion(link->enemy)))
        {
            PhotoEnemy *enemy = link->enemy;
            if (enemy)
                enemy->vtable->destroy(enemy, 1);
        }
        else link->enemy->flags &= ~0x40000u;
        link = next;
    }
    AdvanceStageTimer(&enemies->time);
    return 1;
}

int __fastcall TickPhotoEnemyManager(void *owner)
{
    if (!g_SceneController)
        return 1;
    unsigned int flags = g_SceneController->flags;
    if (((flags >> 2) | flags) & 1 || flags & 0x400 || flags & 2)
        return 1;
    return FinishEnemyPhotoCapture(static_cast<PlayerCameraEnemyManagerView *>(owner));
}
