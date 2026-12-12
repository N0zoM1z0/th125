#include "RuntimeFrameTimingLifecycle.hpp"

namespace
{
struct FrameTimingTaskPrefix
{
    unsigned int flags;
    unsigned char unknown004[8];
    CallbackTaskView *drawTask;
};
}
int __stdcall RegisterRuntimeFrameTiming(RuntimeFrameTimingOwner *time)
{
    CallbackTaskView *task = new CallbackTaskView;
    task->flags.value |= 3;
    task->callback = RuntimeFrameTimingDrawCallback;
    task->initialize = 0;
    task->remove = 0;
    task->context = time;
    RegisterDrawTask(task, 65);
    reinterpret_cast<FrameTimingTaskPrefix *>(time)->drawTask = task;
    return 0;
}
