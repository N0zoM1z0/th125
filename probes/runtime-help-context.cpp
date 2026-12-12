#include "RuntimeHelp.hpp"
#include "RuntimeWorker.hpp"
#include "AnimationVmActions.hpp"
#include "ResourceFile.hpp"

extern "C" int __stdcall RuntimeHelpProbe(RuntimeHelpView *help, MainRuntimeView *runtime,
    RuntimeThreadProcedure entry, int operation, int script, int interrupt,
    const char *filename, unsigned int *size)
{
    if (operation == 0) return UpdateRuntimeSceneAux(reinterpret_cast<RuntimeSceneAuxOwnerView *>(help));
    if (operation == 1) CreateHelpAnimation(help, script);
    else if (operation == 2) HideHelpAnimation(help, script);
    else if (operation == 3) SelectHelpAnimation(help, script);
    else if (operation == 4) DeselectHelpAnimation(help, script);
    else if (operation == 5) return StartRuntimeWorker(runtime, entry);
    else if (operation == 6) SetAnimationInterruptById(help->ids[script], interrupt);
    else if (operation == 7) RunAnimationInterruptById(help->ids[script], interrupt);
    else return LoadResourceFile(filename, size, 0) != 0;
    return 1;
}
