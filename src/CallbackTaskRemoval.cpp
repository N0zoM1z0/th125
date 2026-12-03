#include "CallbackTaskRuntime.hpp"

void __fastcall CallbackTaskRuntimeView::RemoveTask(CallbackTaskView *task)
{
    if (!task) return;
    CallbackTaskLinkView *node;
    for (node = &lists.tick.link; node; node = node->next)
        if (node->task == task) goto found;
    for (node = &lists.draw.link; node; node = node->next)
        if (node->task == task) goto found;
    return;
found:
    if (next == node) next = node->next;
    if (node->previous)
    {
        if (node->next) node->next->previous = node->previous;
        if (node->previous) node->previous->next = node->next;
        node->next = 0;
        node->previous = 0;
        task->callback = 0;
        if (task->flags.value & 1) delete task;
    }
}
