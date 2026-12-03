#include "BgmCommandQueue.hpp"
#include "MainRuntime.hpp"
#include <string.h>

void __stdcall EnqueueBgmCommand(BgmCommandQueueView *queue, int type,
    const char *name, int argument)
{
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[11]);
        ++g_MainRuntime.criticalDepth[11];
    }
    for (int i = 0; i < 31; ++i)
    {
        if (queue->entries[i].type == 0)
        {
            queue->entries[i].type = type;
            queue->entries[i].argument = argument;
            strcpy(queue->entries[i].name, name);
            queue->entries[i].phase = 0;
            break;
        }
    }
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[11]);
        --g_MainRuntime.criticalDepth[11];
    }
}
