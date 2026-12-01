#include "PlayerResources.hpp"
#include "ErrorLog.hpp"

int PlayerSystemView::Initialize()
{
    if (g_GameState.playerCharacter == 0)
        document = LoadAnimationDocumentSlot(7, g_PlayerAnimationFile);
    else
        document = LoadAnimationDocumentSlot(7, g_Player2AnimationFile);
    if (!document || LoadPlayerData(this))
    {
        AppendLog(&g_RuntimeLog.buffer, g_PlayerDataError);
        return -1;
    }

    CallbackTaskView *task = new CallbackTaskView;
    task->callback = PlayerTick;
    task->initialize = 0;
    task->remove = 0;
    task->context = this;
    task->flags.value = (task->flags.value & ~2u) | 1;
    RegisterTickTask(task, 17);
    tickTask = task;
    task = new CallbackTaskView;
    task->callback = PlayerDraw;
    task->initialize = 0;
    task->remove = 0;
    task->context = this;
    task->flags.value = (task->flags.value & ~2u) | 1;
    RegisterDrawTask(task, 24);
    drawTask = task;
    task = new CallbackTaskView;
    task->callback = PlayerExtraDraw;
    task->initialize = 0;
    task->remove = 0;
    task->context = this;
    task->flags.value = (task->flags.value & ~2u) | 1;
    RegisterDrawTask(task, 33);
    extraDrawTask = task;
    ResetPlayerState(this);
    return 0;
}
