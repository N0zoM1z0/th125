#pragma once
#include <stddef.h>

typedef int (__fastcall *TaskCallback)(void *context);
struct CallbackTaskView;
struct CallbackTaskLinkView
{
    CallbackTaskView *task;
    CallbackTaskLinkView *next, *previous;

    void InsertAfter(CallbackTaskLinkView *node)
    {
        if (next)
        {
            node->next = next;
            next->previous = node;
        }
        next = node;
        node->previous = this;
    }
};

struct CallbackTaskFlagsView
{
    unsigned int value;
    CallbackTaskFlagsView() { value &= ~1u; }
};

struct CallbackTaskView
{
    int priority;
    CallbackTaskFlagsView flags;
    TaskCallback callback, initialize, remove;
    CallbackTaskLinkView link;
    void *context;

    CallbackTaskView()
    {
        callback = 0;
        initialize = 0;
        remove = 0;
        priority = 0;
        link.task = this;
        link.next = 0;
        link.previous = 0;
    }

    ~CallbackTaskView()
    {
        callback = 0;
        initialize = 0;
        remove = 0;
    }
};

struct CallbackTaskManagerView
{
    CallbackTaskView tick, draw;
};

extern CallbackTaskManagerView *g_CallbackTaskManager;
int __stdcall RegisterTickTask(CallbackTaskView *task, int priority);
int __stdcall RegisterDrawTask(CallbackTaskView *task, int priority);

typedef char CallbackTaskSize[(sizeof(CallbackTaskView) == 0x24) ? 1 : -1];
typedef char CallbackTaskLinkOffset[(offsetof(CallbackTaskView, link) == 0x14) ? 1 : -1];
typedef char CallbackTaskContextOffset[(offsetof(CallbackTaskView, context) == 0x20) ? 1 : -1];
