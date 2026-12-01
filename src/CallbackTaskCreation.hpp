#pragma once
#include "CallbackTask.hpp"

CallbackTaskView *__stdcall CreateCallbackTask(TaskCallback callback);
CallbackTaskView *__stdcall CreateActiveTickTask(TaskCallback callback, void *context, int priority);
CallbackTaskView *__stdcall CreateActiveDrawTask(TaskCallback callback, void *context, int priority);
CallbackTaskView *__stdcall CreateInactiveTickTask(TaskCallback callback, void *context, int priority);
CallbackTaskView *__stdcall CreateInactiveDrawTask(TaskCallback callback, void *context, int priority);
