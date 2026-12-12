#include "SoundEffectInit.hpp"
#include "SoundEffectLoad.hpp"
#include "RuntimeSoundThreads.hpp"
#include <string.h>

namespace
{
struct RuntimeSoundLoadingView
{
    unsigned char unknown000[0x5378];
    HANDLE thread;
    HANDLE worker;
    DWORD threadId;
    int loadState;
    HWND window;
    int finished;
    int musicVolumePercent, effectsVolumePercent, attenuation;
};
typedef char RuntimeSoundLoadingSize[(sizeof(RuntimeSoundLoadingView) == 0x539c) ? 1 : -1];
}

void RuntimeSoundLoadingThread()
{
    RuntimeSoundLoadingView &sound = reinterpret_cast<RuntimeSoundLoadingView &>(g_BulletSoundPlayer);
    reinterpret_cast<SoundEffectInitView &>(sound).InitializeSoundEffects(sound.window);
    while (!sound.loadState)
        Sleep(1);
    sound.finished = 1;
}

int __stdcall StartRuntimeSoundLoading(HWND window)
{
    RuntimeSoundLoadingView *sound = reinterpret_cast<RuntimeSoundLoadingView *>(&g_BulletSoundPlayer);
    memset(sound, 0, sizeof(*sound));
    sound->window = window;
    sound->thread = CreateThread(0, 0,
        reinterpret_cast<LPTHREAD_START_ROUTINE>(RuntimeSoundLoadingThread), sound, 0, &sound->threadId);
    return 0;
}
