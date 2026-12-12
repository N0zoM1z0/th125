#include "SceneCompletionInitialize.hpp"
#include "PlayerCameraUpdate.hpp"
#include "BulletTransform.hpp"
#include "BulletSoundQueue.hpp"
#include "AnimationVmLookup.hpp"
#include "DebugText.hpp"
#include "MainRuntime.hpp"
#include "GameState.hpp"
#include <string.h>

namespace
{
// The initializer owns the name at +0x78 in the observed 0xc0-byte
// scene completion allocation. The remainder of the prefix is shared
// with the state update and completion timing views.
struct SceneCompletionInitializationView : SceneCompletionUpdateView
{
    char name[0x48];
};
struct SceneCompletionAnimationPrefix
{
    unsigned char unknown000[0x10];
    AnimationVmId effectId;
};
struct SceneCompletionDebugDocument
{
    unsigned char unknown000[0x1c83c];
    AnimationDocumentView *document;
};
struct SceneCompletionRuntimeDocument
{
    unsigned char unknown000[0x588];
    AnimationDocumentView *document;
};
struct SceneCompletionEnemyDocument
{
    unsigned char unknown000[0x80];
    AnimationDocumentView *document;
};
struct SceneCompletionChild
{
    unsigned char unknown000[0x40c];
    int duration;
};
typedef char SceneCompletionInitSize[(sizeof(SceneCompletionInitializationView) == 0xc0) ? 1 : -1];
typedef char SceneCompletionNameOffset[(offsetof(SceneCompletionInitializationView, name) == 0x78) ? 1 : -1];

__forceinline AnimationVmId CreateCompletionAnimation(AnimationDocumentView *document, int script)
{
    return SpawnDocumentAnimation(document, script, 23, 0, 0);
}
__forceinline AnimationVmView *FindCompletionAnimation(AnimationVmId &id, AnimationManagerView *animations)
{
    AnimationVmView *vm = FindAnimationVm(animations, id);
    if (!vm) id.value = 0;
    return vm;
}
__forceinline AnimationVmView *FindCompletionChild(AnimationVmView *root, short script)
{
    for (AnimationVmLinkView *node = reinterpret_cast<AnimationVmLinkView *>(
        reinterpret_cast<unsigned char *>(root) + 0x10); node; node = node->next)
    {
        if (reinterpret_cast<CreatedAnimationVmView *>(node->vm)->scriptIndex == script)
            return node->vm;
    }
    return 0;
}
}

// The second integer opcode argument is retained in the source interface,
// but the shipped initializer takes its duration from the scene timer.
void __stdcall InitializeSceneCompletion(const char *name, int sceneIndex, int scriptParameter)
{
    SceneCompletionInitializationView *stage =
        reinterpret_cast<SceneCompletionInitializationView *>(g_SceneCompletionTiming);
    if (!(stage->time.flags & 1))
    {
        stage->time.fraction = 0.0f;
        stage->time.current = 0;
        stage->time.previous = -999999;
        stage->time.scale = &g_AnimationTimeScale;
        stage->time.flags |= 1;
    }
    stage->time.fraction = 0.0f;
    stage->time.current = 0;
    stage->time.previous = -1;
    stage->sceneIndex = sceneIndex;
    strcpy(stage->name, name);
    stage->flags = (stage->flags & ~0x78u) | 3u;
    stage->activeFrames = 1;

    AnimationVmId animation;
    animation = CreateCompletionAnimation(
        reinterpret_cast<SceneCompletionDebugDocument *>(g_DebugTextManager)->document, 1);
    stage->followerIds[0] = animation;
    animation = CreateCompletionAnimation(
        reinterpret_cast<SceneCompletionRuntimeDocument &>(g_MainRuntime).document, 74);
    stage->followerIds[1] = animation;

    AnimationVmView *nameVm = FindCompletionAnimation(stage->followerIds[1], g_AnimationManager);
    // The original assumes the name VM is present after creation.
    nameVm->FormatRightAlignedText(0xffffffu, 0, 0, 0, name);
    g_BulletSoundPlayer.Play(34);

    animation = CreateCompletionAnimation(g_BulletManager->document, 141);
    stage->positionVmId = animation;
    stage->position = g_PlayerCameraEnemies->target->position;
    AnimationManagerView *animations = g_AnimationManager;
    CreatedAnimationVmView *vm = reinterpret_cast<CreatedAnimationVmView *>(
        FindAnimationVm(animations, stage->positionVmId));
    if (vm)
    {
        vm->position.x = static_cast<float>(stage->position.x + 128.0 + 192.0);
        vm->position.y = static_cast<float>(stage->position.y + 16.0);
        vm->position.z = stage->position.z;
    }

    scriptParameter = g_GameState.time.current;
    AnimationVmView *root = FindCompletionAnimation(stage->positionVmId, animations);
    // The original requires both script children to exist.
    reinterpret_cast<SceneCompletionChild *>(FindCompletionChild(root, 139))->duration = scriptParameter;
    root = FindCompletionAnimation(stage->positionVmId, animations);
    reinterpret_cast<SceneCompletionChild *>(FindCompletionChild(root, 140))->duration = scriptParameter;
    stage->scoreDuration = scriptParameter;

    stage->score = (g_GameState.currentSceneIndex +
        static_cast<int>(g_GameState.unknown04c)) * 2000000;
    stage->scoreInitial = stage->score;
    if (stage->scoreInitial >= 100000000)
        stage->scoreInitial = 99999999;

    CreateCompletionAnimation(g_BulletManager->document, 151);
    animation = CreateCompletionAnimation(reinterpret_cast<SceneCompletionEnemyDocument *>(
        g_PlayerCameraEnemies)->document, 0);
    reinterpret_cast<SceneCompletionAnimationPrefix *>(stage)->effectId = animation;
}
