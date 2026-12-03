#pragma once
#include "BulletSoundQueue.hpp"
#include "SoundEffectPlayback.hpp"

struct BgmSoundDevice;
struct SoundInitDevice;

// Partial initialization view of the sound manager, including its live voice table.
struct SoundEffectInitView
{
    SoundInitDevice *device;
    DWORD unknown004;
    BgmSoundBufferView *silentBuffer;
    HWND timerWindow;
    BgmSoundDevice *deviceOwner;
    DWORD workerId;
    HANDLE worker;
    DWORD unknown01c;
    int pending[12];
    unsigned char unknown050[0x1988 - 0x50];
    SoundEffectPlaybackView voices[69];
    unsigned char unknown2000[0x5390 - 0x2000];
    int musicVolumePercent, effectsVolumePercent;

    int InitializeSoundEffects(HWND window);
};

typedef char SoundInitVoicesOffset[(offsetof(SoundEffectInitView, voices) == 0x1988) ? 1 : -1];
typedef char SoundInitVolumeOffset[(offsetof(SoundEffectInitView, musicVolumePercent) == 0x5390) ? 1 : -1];

extern const char *const g_SoundWaveFilenames[58];
HRESULT __stdcall SetPrimaryAudioFormat(BgmSoundDevice *owner);
