#include "RuntimeSoundThreads.hpp"
#include "SoundEffectLoad.hpp"

int StopRuntimeSoundThreads()
{
    if (g_SoundEffectThread)
    {
        if (!g_SoundEffectLoadState) g_SoundEffectLoadState = 1;
        while (WaitForSingleObject(g_SoundEffectThread, 100) == WAIT_TIMEOUT)
            Sleep(1);
        while (WaitForSingleObject(g_SoundEffectWorker, 100) == WAIT_TIMEOUT)
            Sleep(1);
        CloseHandle(g_SoundEffectThread);
        CloseHandle(g_SoundEffectWorker);
        g_SoundEffectThread = 0;
        g_SoundEffectWorker = 0;
    }
    return 0;
}
