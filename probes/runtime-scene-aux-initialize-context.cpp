#include "RuntimeSceneAuxOwner.hpp"
#include "RuntimeWorker.hpp"
#include "AnimationDocumentLifetime.hpp"

int __stdcall InitializeRuntimeSceneAux(RuntimeSceneAuxOwnerView *owner);

extern "C" int __stdcall RuntimeSceneAuxInitializeProbe(RuntimeSceneAuxOwnerView *owner,
    MainRuntimeView *runtime, RuntimeThreadProcedure entry, int operation, int priority,
    const char *filename)
{
    if (operation == 0) return InitializeRuntimeSceneAux(owner);
    if (operation == 1) return RegisterTickTask(owner->tickTask, priority);
    if (operation == 2) return RegisterDrawTask(owner->drawTask, priority);
    if (operation == 3) return LoadAnimationDocumentSlot(priority, filename) != 0;
    return StartRuntimeWorker(runtime, entry);
}
