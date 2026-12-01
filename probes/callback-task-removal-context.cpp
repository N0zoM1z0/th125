#include "CallbackTaskRuntime.hpp"

extern "C" int __stdcall CallbackTaskRemovalProbe(CallbackTaskRuntimeView *manager)
{
    return DispatchTickTasks(manager) + DispatchDrawTasks();
}
