#include "RuntimeSceneUpdate.hpp"
#include "RuntimeCritical.hpp"
#include "CallbackTask.hpp"

extern "C" int __stdcall RuntimeSceneUpdateProbe(MainRuntimeView *self,
    CallbackTaskView *task, int section)
{
    task->callback = reinterpret_cast<TaskCallback>(UpdateRuntimeFrame);
    int result = UpdateRuntimeFrame(self) + UpdateRuntimeScene(self);
    LeaveRuntimeCriticalSection(self, section);
    return result;
}
