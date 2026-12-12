#include "RuntimeHelp.hpp"
#include "MainMenuInput.hpp"
#include "RuntimeWorker.hpp"
#include "AnimationTextureClear.hpp"
#include "AnimationTextureUpload.hpp"
#include "AnimationVmActions.hpp"
#include "BulletSoundQueue.hpp"
#include "StageTween.hpp"
#include <stdio.h>
#include <stdlib.h>

extern const char g_RuntimeHelpImageFormat[] = "help_%.2d.png";

namespace
{
__forceinline void ResetHelpTimer(StageTimerView &time)
{
    if (!(time.flags & 1))
    {
        time.fraction = 0.0f;
        time.current = 0;
        time.previous = -999999;
        time.scale = &g_AnimationTimeScale;
        time.flags |= 1;
    }
    time.fraction = 0.0f;
    time.current = 0;
    time.previous = -1;
}

__forceinline void AdvanceHelpTimer(StageTimerView &time)
{
    int previous = time.current;
    time.previous = previous;
    if (*time.scale > static_cast<double>(0.99f) && *time.scale < 1.01f)
    {
        time.current = previous + 1;
        time.fraction = static_cast<float>(time.fraction + 1.0);
    }
    else
    {
        time.fraction = *time.scale + time.fraction;
        time.current = static_cast<int>(time.fraction);
    }
}
}

int __stdcall UpdateRuntimeSceneAux(RuntimeSceneAuxOwnerView *owner)
{
    RuntimeHelpView *help = reinterpret_cast<RuntimeHelpView *>(owner);
    switch (help->state)
    {
    case 0:
        help->state = 1;
        break;
    case 1:
        switch (help->pageState)
        {
        case 0:
            help->selection.count = 8;
            if (help->selection.count < 0)
                help->selection.index = help->selection.count - 1;
            else
                help->selection.index = 0;
            help->selection.wrap = 1;
            for (int i = 0; i < 8; ++i)
            {
                help->ids[i] = CreateSecondaryDocumentAnimation(help->document, i);
                RunAnimationInterruptById(help->ids[i], help->selection.index == i ? 2 : 3);
            }
            ClearAnimationTexture(&help->document->textures[1]);
            help->pageState = 1;
            // fall through to selection input
        case 1:
            if (help->time.current < 20) break;
            help->selection.previous = help->selection.index;
            if ((g_MainMenuInput.pressed & 8) || (g_MainMenuInput.repeated & 8))
                help->selection.Move(-1);
            if ((g_MainMenuInput.pressed & 0x10) || (g_MainMenuInput.repeated & 0x10))
                help->selection.Move(1);
            if (help->selection.previous != help->selection.index)
            {
                g_BulletSoundPlayer.Play(10);
                for (int i = 0; i < 8; ++i)
                    RunAnimationInterruptById(help->ids[i], help->selection.index == i ? 2 : 3);
            }
            if (g_MainMenuInput.pressed & 0x80001)
                goto loadPage;
            if (g_MainMenuInput.pressed & 0x8000006)
            {
                g_BulletSoundPlayer.Play(9);
                for (int i = 0; i < 8; ++i)
                    SetAnimationInterruptById(help->ids[i], 1);
                help->state = 2;
                help->pageState = 0;
                ResetHelpTimer(help->time);
            }
            break;
        case 3:
            UploadAnimationTextureImage(&help->document->textures[1], help->image,
                help->imageBytes, 1);
            if (help->image)
            {
                free(help->image);
                help->image = 0;
            }
            help->image = 0;
            help->document->textures[1].texture->PreLoad();
            CreateHelpAnimation(help, 9);
            help->pageState = 4;
            SetStageTimer(&help->time, 0);
            // fall through to the page input
        case 4:
            if (help->time.current < 20) break;
            if ((g_MainMenuInput.pressed & 0x10) && help->selection.index < 7)
            {
                g_BulletSoundPlayer.Play(60);
                help->selection.Move(1);
                SetAnimationInterruptById(help->ids[9], 1);
                goto loadPage;
            }
            if ((g_MainMenuInput.pressed & 8) && help->selection.index > 0)
            {
                g_BulletSoundPlayer.Play(60);
                help->selection.Move(-1);
                SetAnimationInterruptById(help->ids[9], 1);
                goto loadPage;
            }
            if (g_MainMenuInput.pressed & 0x8080007)
            {
                g_BulletSoundPlayer.Play(9);
                help->pageState = 1;
                SetStageTimer(&help->time, 0);
                SetAnimationInterruptById(help->ids[9], 1);
                for (int i = 0; i < 8; ++i)
                {
                    CreateHelpAnimation(help, i);
                    if (help->selection.index == i) SelectHelpAnimation(help, i);
                    else DeselectHelpAnimation(help, i);
                }
            }
            break;
        default:
            break;
loadPage:
            g_BulletSoundPlayer.Play(7);
            help->pageState = 2;
            SetStageTimer(&help->time, 0);
            sprintf(help->filename, g_RuntimeHelpImageFormat, help->selection.index);
            StartRuntimeWorker(&g_MainRuntime, reinterpret_cast<RuntimeThreadProcedure>(LoadRuntimeHelpImage));
            for (int i = 0; i < 8; ++i)
                HideHelpAnimation(help, i);
            break;
        }
        break;
    case 2:
        if (help->time.current >= 30)
            help->finished = 1;
        break;
    }
    AdvanceHelpTimer(help->time);
    return 1;
}
