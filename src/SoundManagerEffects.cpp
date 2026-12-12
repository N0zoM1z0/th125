#include "SoundEffectInit.hpp"
#include "RuntimeSoundThreads.hpp"
#include "MainRuntime.hpp"

namespace
{
struct SoundEffectSettingsView
{
    unsigned char unknown000[0x1e8];
    signed char volume, enabled;
};
struct SoundEffectGainView
{
    unsigned char unknown000[0x5390];
    int volume, enabled, attenuation;
};
typedef char SoundEffectGainOffset[(offsetof(SoundEffectGainView, attenuation) == 0x5398) ? 1 : -1];
}

// Restore the configured effect gain after clearing the pending sound slots.
int __stdcall ResetSoundManagerEffects(SoundEffectInitView *self)
{
    for (int i = 0; i < 12; ++i)
        self->pending[i] = -1;
    StopRuntimeSoundThreads();
    if (!self->deviceOwner)
        return -1;
    if (self->device)
    {
        const SoundEffectSettingsView &settings =
            reinterpret_cast<const SoundEffectSettingsView &>(g_MainRuntime);
        SoundEffectGainView &gain = *reinterpret_cast<SoundEffectGainView *>(self);
        gain.volume = settings.volume;
        gain.enabled = settings.enabled;
        if (gain.enabled)
        {
            float value = static_cast<float>(gain.volume / 100.0);
            value = 1.0f - value;
            value *= value;
            value *= value;
            value = 1.0f - value;
            gain.attenuation = -5000 - static_cast<int>(value * -5000.0);
        }
        else
            gain.attenuation = -10000;
    }
    return 0;
}
