#include "SceneCompletionUpdate.hpp"
#include "StageTween.hpp"
#include "ReplayScene.hpp"
#include "PlayerCameraUpdate.hpp"
#include "AnimationVmActions.hpp"

namespace
{
struct ScenePosition : CameraVector
{
    __forceinline ScenePosition operator-(const CameraVector &other) const
    {
        ScenePosition result;
        result.x = x - other.x;
        result.y = y - other.y;
        result.z = z - other.z;
        return result;
    }
    __forceinline ScenePosition operator*(double scale) const
    {
        ScenePosition result;
        result.x = static_cast<float>(x * scale);
        result.y = static_cast<float>(y * scale);
        result.z = static_cast<float>(z * scale);
        return result;
    }
    __forceinline void operator+=(const ScenePosition &delta)
    {
        x += delta.x;
        y += delta.y;
        z += delta.z;
    }
    __forceinline void PositionAnimation(AnimationVmId id) const
    {
        CreatedAnimationVmView *vm = reinterpret_cast<CreatedAnimationVmView *>(
            FindAnimationVm(g_AnimationManager, id));
        if (vm)
        {
            // Read the published world position when positioning the VM,
            // after its independent registry lookup.
            const volatile CameraVector &published = *this;
            vm->position.x = static_cast<float>(published.x + 128.0 + 192.0);
            vm->position.y = static_cast<float>(published.y + 16.0);
            vm->position.z = published.z;
        }
    }
};
}

int __stdcall UpdateSceneCompletionState(SceneCompletionUpdateView *self)
{
    if (self->flags & 1u)
    {
        ++self->activeFrames;
        if (self->time.current >= 60)
            g_SceneReplay->flags &= ~1u;
        if (self->time.current >= 300 && !(self->flags & 8u))
        {
            const int reduction = (self->scoreInitial - self->scoreInitial / 4) /
                (self->scoreDuration - 300);
            int score = self->score - reduction;
            int roundingBase = 10;
            self->score = score - score % roundingBase;
        }
        AdvanceStageTimer(&self->time);
        if (self->time.current >= 120)
        {
            if (!(self->flags & 4u))
            {
                if (g_PlayerSystem->position.y < 96.0f)
                {
                    AnimationVmId *follower = self->followerIds;
                    int remaining = 3;
                    do
                    {
                        SetAnimationInterruptById(*follower, 3);
                        ++follower;
                    } while (--remaining);
                    self->flags |= 4u;
                }
            }
            else if (g_PlayerSystem->position.y > 128.0f)
            {
                AnimationVmId *follower = self->followerIds;
                int remaining = 3;
                do
                {
                    SetAnimationInterruptById(*follower, 2);
                    ++follower;
                    --remaining;
                } while (remaining);
                self->flags &= ~4u;
            }
        }

        ScenePosition &position = reinterpret_cast<ScenePosition &>(self->position);
        const ScenePosition &target = reinterpret_cast<const ScenePosition &>(
            g_PlayerCameraEnemies->target->position);
        position += (target - position) * static_cast<double>(0.05f);
        position.PositionAnimation(self->positionVmId);
    }
    return 1;
}

int __fastcall SceneCompletionTickCallback(void *context)
{
    return UpdateSceneCompletionState(static_cast<SceneCompletionUpdateView *>(context));
}
