#include "SoundEffectInit.hpp"
#include "BgmMemoryPlayer.hpp"
#include "ErrorLog.hpp"
#include "SoundEffectLoad.hpp"
#include <mmreg.h>
#include <string.h>

struct SoundInitDevice : BgmDirectSoundView
{
    virtual HRESULT __stdcall GetCaps(struct _DSCAPS *) = 0;
    virtual HRESULT __stdcall DuplicateSoundBuffer(BgmSoundBufferView *, BgmSoundBufferView **) = 0;
    virtual HRESULT __stdcall SetCooperativeLevel(HWND, DWORD) = 0;
};

extern "C" HRESULT WINAPI DirectSoundCreate8(LPCGUID, BgmDirectSoundView **, IUnknown *);

extern const char g_SoundInitFailure[] = "DirectSound \x83I\x83u\x83W\x83\x46\x83N\x83g\x82\xcc\x8f\x89\x8a\xfa\x89\xbb\x82\xaa\x8e\xb8\x94s\x82\xb5\x82\xbd\x82\xe6\r\n";
extern const char g_SoundInitWaveFailure[] = "error : Sound \x83t\x83@\x83\x43\x83\x8b\x82\xaa\x93\xc7\x82\xdd\x8d\x9e\x82\xdf\x82\xc8\x82\xa2 \x83\x66\x81[\x83^\x82\xf0\x8am\x94\x46 %s\r\n";
extern const char g_SoundInitSuccess[] = "DirectSound \x82\xcd\x90\xb3\x8f\xed\x82\xc9\x8f\x89\x8a\xfa\x89\xbb\x82\xb3\x82\xea\x82\xdc\x82\xb5\x82\xbd\r\n";

static __forceinline void ReleaseDevice(BgmSoundDevice *owner)
{
    if (owner->directSound)
    {
        owner->directSound->Release();
        owner->directSound = 0;
    }
}

static __forceinline HRESULT OpenAudioDevice(BgmSoundDevice *owner, HWND window)
{
    ReleaseDevice(owner);
    HRESULT hr = DirectSoundCreate8(0, &owner->directSound, 0);
    if (FAILED(hr)) return hr;
    hr = static_cast<SoundInitDevice *>(owner->directSound)->SetCooperativeLevel(window, 2);
    if (FAILED(hr)) return hr;
    SetPrimaryAudioFormat(owner);
    return S_OK;
}

static __forceinline DWORD VoiceNumber(const BulletSoundMetadata *metadata)
{
    return *reinterpret_cast<const DWORD *>(metadata);
}

static __forceinline DWORD SampleNumber(const BulletSoundMetadata *metadata)
{
    return reinterpret_cast<const DWORD *>(metadata)[1];
}

static __forceinline void InitializeVoice(SoundEffectPlaybackView *voice, int index)
{
    voice->priority = -1;
    const BulletSoundMetadata *metadata = g_BulletSoundMetadata;
    while (metadata && VoiceNumber(metadata) != static_cast<DWORD>(index))
        ++metadata;
    voice->index = index;
    voice->metadata = reinterpret_cast<const SoundEffectPlaybackMetadata *>(metadata);
}

int SoundEffectInitView::InitializeSoundEffects(HWND window)
{
    for (int index = 0; index < 69; ++index)
        InitializeVoice(&voices[index], index);
    for (int i = 0; i < 12; ++i) pending[i] = -1;

    BgmSoundDevice *owner = new BgmSoundDevice();
    deviceOwner = owner;
    if (FAILED(OpenAudioDevice(owner, window))) goto DeviceFailure;
    device = static_cast<SoundInitDevice *>(deviceOwner->directSound);
    {
        WAVEFORMATEX format;
        memset(&format, 0, sizeof(format));
        BgmBufferDescriptor descriptor;
        memset(&descriptor, 0, sizeof(descriptor));
        format.wFormatTag = WAVE_FORMAT_PCM;
        format.nChannels = 2;
        format.cbSize = 0;
        format.wBitsPerSample = 16;
        descriptor.format = &format;
        format.nBlockAlign = 4;
        worker = 0;
        descriptor.size = sizeof(descriptor);
        descriptor.flags = 0x8008;
        descriptor.bytes = 0x8000;
        format.nSamplesPerSec = 44100;
        format.nAvgBytesPerSec = 176400;
        if (FAILED(device->CreateSoundBuffer(&descriptor, &silentBuffer, 0))) return -1;
        void *first, *second;
        DWORD firstSize, secondSize;
        BgmSoundBufferView *buffer = silentBuffer;
        if (FAILED(buffer->vtable->lock(buffer, 0, 0x8000, &first, &firstSize, &second, &secondSize, 0)))
            return -1;
        memset(first, 0, 0x8000);
        buffer = silentBuffer;
        buffer->vtable->unlock(buffer, first, firstSize, second, secondSize);
        buffer = silentBuffer;
        buffer->vtable->play(buffer, 0, 0, 1);
    }
    musicVolumePercent = 100;
    effectsVolumePercent = 100;
    SetTimer(window, 0, 250, 0);
    timerWindow = window;

    {
        SoundEffectPlaybackView *voice = reinterpret_cast<SoundEffectInitView &>(g_BulletSoundPlayer).voices;
        const BulletSoundMetadata *metadata = g_BulletSoundMetadata;
        int index = 0;
        for (; metadata < g_BulletSoundMetadata + 69; ++metadata, ++voice, ++index)
        {
            if (g_SoundEffectLoadState == 2) return -1;
            if (LoadSoundEffectVoice(voice, g_SoundWaveFilenames[SampleNumber(metadata)]) != 0)
            {
                AppendLog(&g_RuntimeLog.buffer, g_SoundInitWaveFailure,
                    g_SoundWaveFilenames[SampleNumber(&g_BulletSoundMetadata[index])]);
                return -1;
            }
        }
    }
    AppendLog(&g_RuntimeLog.buffer, g_SoundInitSuccess);
    return 0;

DeviceFailure:
    AppendLog(&g_RuntimeLog.buffer, g_SoundInitFailure);
    owner = deviceOwner;
    if (owner)
    {
        ReleaseDevice(owner);
        delete owner;
        deviceOwner = 0;
    }
    return -1;
}
