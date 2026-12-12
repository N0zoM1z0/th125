#include "SoundManagerRelease.hpp"
#include "SoundEffectInit.hpp"
#include "BgmMemoryPlayer.hpp"
#include "BgmStop.hpp"
#include <stdlib.h>

namespace
{
struct SoundManagerReleaseView
{
    BgmDirectSoundView *device;
    unsigned int unknown004;
    BgmSoundBufferView *silentBuffer;
    HWND window;
    BgmSoundDevice *owner;
    unsigned char unknown014[0x18c0 - 0x14];
    void *trackAllocations[16];
    unsigned char unknown1900[0x1984 - 0x1900];
    void *tracks;
    SoundEffectPlaybackView voices[69];
    void *effectData[58];
};
typedef char SoundReleaseLayout[(
    offsetof(SoundManagerReleaseView, owner) == 0x10 &&
    offsetof(SoundManagerReleaseView, trackAllocations) == 0x18c0 &&
    offsetof(SoundManagerReleaseView, tracks) == 0x1984 &&
    offsetof(SoundManagerReleaseView, voices) == 0x1988 &&
    offsetof(SoundManagerReleaseView, effectData) == 0x2000 &&
    sizeof(SoundManagerReleaseView) == 0x20e8) ? 1 : -1];

inline void DeleteSoundDevice(BgmSoundDevice *owner)
{
    if (owner->directSound)
    {
        owner->directSound->Release();
        owner->directSound = 0;
    }
    delete owner;
}
}

// Release the sample bank first, then shut down the timer/stream and
// dispose of the DirectSound resources and cached music allocations.
int ReleaseSoundManager()
{
    SoundManagerReleaseView &audio = reinterpret_cast<SoundManagerReleaseView &>(g_BulletSoundPlayer);
    if (audio.tracks)
    {
        free(audio.tracks);
        audio.tracks = 0;
    }
    for (int index = 0; index < 69; ++index)
    {
        SoundEffectPlaybackView &voice = audio.voices[index];
        if (voice.buffer)
        {
            reinterpret_cast<IUnknown *>(voice.buffer)->Release();
            voice.buffer = 0;
        }
    }
    for (int index = 0; index < 58; ++index)
    {
        if (audio.effectData[index])
        {
            free(audio.effectData[index]);
            audio.effectData[index] = 0;
        }
    }
    if (audio.owner)
    {
        KillTimer(audio.window, 1);
        ShutdownBgmWorker(reinterpret_cast<BgmWorkerView *>(&g_BulletSoundPlayer));
        audio.device = 0;
        audio.silentBuffer->vtable->stop(audio.silentBuffer);
        if (audio.silentBuffer)
        {
            reinterpret_cast<IUnknown *>(audio.silentBuffer)->Release();
            audio.silentBuffer = 0;
        }
        if (g_BgmFadePlayer)
        {
            g_BgmFadePlayer->vtable->release(g_BgmFadePlayer, 1);
            g_BgmFadePlayer = 0;
        }
        if (audio.owner)
        {
            DeleteSoundDevice(audio.owner);
            audio.owner = 0;
        }
        for (int index = 0; index < 16; ++index)
        {
            if (audio.trackAllocations[index])
            {
                free(audio.trackAllocations[index]);
                audio.trackAllocations[index] = 0;
            }
        }
    }
    return 0;
}
