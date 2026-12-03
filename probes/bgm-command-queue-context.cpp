// Compile-only volume and stop requests, matching the observed menu callers.
#include "BgmCommandQueue.hpp"

extern const char g_BgmVolumeCommandName[], g_BgmIdleCommandName[];

extern "C" void __stdcall BgmQueueProbe(BgmCommandQueueView *queue, int volume, int mode)
{
    EnqueueBgmCommand(queue, 8, g_BgmVolumeCommandName, volume);
    EnqueueBgmCommand(queue, mode ? 4 : 3, g_BgmIdleCommandName, 0);
}
