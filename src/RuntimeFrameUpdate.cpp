#include "RuntimeSceneUpdate.hpp"
#include "RuntimeSceneState.hpp"
#include "BgmCommandDispatch.hpp"
#include "BgmFade.hpp"
#include "AnimationDocumentQueue.hpp"
#include "MainMenuInput.hpp"

unsigned int PollKeyboardInput();

int __fastcall UpdateRuntimeFrame(MainRuntimeView *self)
{
    if ((self->flags & 0x180) == 0x80 && !RuntimeSceneState(self).pendingWorker)
        RuntimeSceneState(&g_MainRuntime).next = 3;
    DispatchAudioCommands();
    AdvanceBgmFade();
    PollKeyboardInput();
    if (ProcessAnimationDocumentQueue())
        return 4;

    RuntimeResizeStateView &resize = RuntimeResizeState(&g_MainRuntime);
    if (!resize.delay || --resize.delay <= 0)
    {
        if (g_MainMenuInput.pressed & 0x800000)
        {
            resize.pending = 1;
            ++resize.cycle;
        }
    }
    int result = RuntimeSceneState(self).frameResult;
    if (result) return result == 2 ? 4 : 1;
    result = UpdateRuntimeScene(self);
    if (result != 1) return result;
    return 1;
}
