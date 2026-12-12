#include "SoundEffectInit.hpp"

int __stdcall StartRuntimeSoundLoading(HWND window);

// Retain both the global loading entry and the general initializer call.
extern "C" int __stdcall RuntimeSoundLoadingProbe(SoundEffectInitView *audio,
    HWND window, bool start)
{
    if (start) return StartRuntimeSoundLoading(window);
    return audio->InitializeSoundEffects(window);
}
