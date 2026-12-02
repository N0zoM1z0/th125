#include "PlayerCameraUpdate.hpp"
#include "BulletManager.hpp"
#include "BulletSoundQueue.hpp"
#include "StageTween.hpp"

void __stdcall ChargePlayerCamera(PlayerCameraUpdateView *camera)
{
    // +0x13C4 counts frames spent holding the charging combination.
    if (!(camera->flags & 2))
    {
        SceneRefreshView *scene = g_SceneRefresh;
        if (camera->charge < 1.0f)
        {
            if ((g_PlayerCameraInput.current & 5) == 5 && !scene->suppressed)
            {
                ++camera->unknown13c4;
                if (camera->unknown13c4 >= 5)
                {
                    camera->flags |= 2;
                    if (!(g_SceneController->flags & 0x200)) g_BulletSoundPlayer.Play(0x1f);
                    SetStageTimer(&camera->time1364, 0);
                    goto held;
                }
            }
            else camera->unknown13c4 = 0;
        }
        if (!(g_PlayerCameraInput.current & 1) && !scene->suppressed)
        {
            ++camera->shotCount;
            camera->flags &= ~0x20u;
        }
        else camera->shotCount = 0;
    }
    else
    {
        if (g_SceneController->flags & 0x200) StopPlayerCameraSound(0x1f);
        if (camera->unknown13c4 > 60 ||
            (camera->readyTime.current != camera->readyTime.previous && camera->readyTime.current % 2 == 0))
        {
            CreateDocumentAnimation(g_BulletManager->document, 0x60, 0x17, 1,
                &g_PlayerSystem->position);
        }
        camera->flags |= 0x20;
        ++camera->unknown13c4;
        camera->shotCount = 0;
        if ((g_PlayerCameraInput.current & 5) == 5 && !g_SceneRefresh->suppressed)
        {
held:
            double rate;
            if (camera->unknown13c4 < 70)
                rate = (static_cast<double>(camera->unknown13c4) * 3.0 / 800.0) / 70.0
                    + static_cast<double>(0.00125f);
            else rate = static_cast<double>(0.005f);
            camera->charge = static_cast<float>(rate * g_AnimationTimeScale + camera->charge);
            if (!(camera->charge > 1.0f)) return;
            camera->flags &= ~2u;
            camera->charge = 1.0f;
        }
        else camera->flags &= ~2u;
        camera->unknown13c4 = 0;
        StopPlayerCameraSound(0x1f);
    }
    double rate;
    if (camera->time1364.fraction < 60.0)
        rate = (static_cast<double>(camera->time1364.fraction) / 800.0) / 60.0
            + static_cast<double>(0.000625f);
    else rate = static_cast<double>(0.001875f);
    camera->charge = static_cast<float>(rate * g_AnimationTimeScale + camera->charge);
    if (camera->charge > 1.0f) camera->charge = 1.0f;
    AdvanceStageTimer(&camera->time1364);
}
