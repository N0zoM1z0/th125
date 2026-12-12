#include "SceneCompletionUpdate.hpp"
#include "ReplayScene.hpp"
#include "AnimationVmActions.hpp"

namespace
{
struct SceneCompletionEffectPrefix
{
    unsigned char unknown000[0x10];
    AnimationVmId effectId;
};
}

void FinishSceneCompletion()
{
    SceneCompletionUpdateView *stage =
        reinterpret_cast<SceneCompletionUpdateView *>(g_SceneCompletionTiming);
    if (stage->flags & 1u)
    {
        g_SceneReplay->flags |= 1u;
        SetAnimationInterruptById(stage->followerIds[0], 1);
        SetAnimationInterruptById(stage->followerIds[1], 1);
        SetAnimationInterruptById(stage->followerIds[2], 1);
        volatile unsigned int &flags = stage->flags;
        flags &= ~1u;
        SceneCompletionEffectPrefix *effect =
            reinterpret_cast<SceneCompletionEffectPrefix *>(stage);
        RetireAnimationVmById(AnimationVmId(static_cast<const volatile unsigned int &>(effect->effectId.value)));
        effect->effectId.value = 0;
        flags &= ~0x20u;
        RetireAnimationVmById(stage->positionVmId);
        stage->positionVmId.value = 0;
    }
}
