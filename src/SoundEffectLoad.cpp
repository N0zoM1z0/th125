#include "SoundEffectLoad.hpp"
#include "BgmTrackPrepare.hpp"
#include "BgmTrackSelect.hpp"
#include "BulletSoundQueue.hpp"
#include "ErrorLog.hpp"
#include <mmreg.h>
#include <stdlib.h>
#include <string.h>

namespace
{
struct SoundEffectDevice : BgmDirectSoundView
{
    virtual HRESULT __stdcall GetCaps(struct _DSCAPS *) = 0;
    virtual HRESULT __stdcall DuplicateSoundBuffer(BgmSoundBufferView *, BgmSoundBufferView **) = 0;
};

struct SoundEffectAssetsView
{
    BulletSoundPlayerView player;
    unsigned char *waves[58];

    SoundEffectDevice *Device() const
    {
        return *reinterpret_cast<SoundEffectDevice *const *>(&player);
    }
};

typedef char SoundEffectWavesOffset[(offsetof(SoundEffectAssetsView, waves) == 0x2000) ? 1 : -1];
typedef char SoundEffectWaveFormatSize[(sizeof(WAVEFORMATEX) == 18) ? 1 : -1];

inline DWORD SampleId(const SoundEffectPlaybackView *voice)
{
    return *reinterpret_cast<const DWORD *>(voice->metadata->prefix + 4);
}

__forceinline void ReleaseWave(SoundEffectAssetsView &assets, SoundEffectPlaybackView *voice)
{
    unsigned char *wave = assets.waves[SampleId(voice)];
    if (wave)
    {
        free(wave);
        assets.waves[SampleId(voice)] = 0;
    }
}
} // namespace

// Retail diagnostics are encoded as Shift-JIS.
extern const char g_InvalidSoundRiff[] = "Wav \x83\x74\x83\x40\x83\x43\x83\x8b\x82\xb6\x82\xe1\x82\xc8\x82\xa2 %s\r\n";
extern const char g_InvalidSoundWave[] = "Wav \x83\x74\x83\x40\x83\x43\x83\x8b\x82\xb6\x82\xe1\x82\xc8\x82\xa2? %s\r\n";

const unsigned char *__stdcall FindSoundWaveChunk(const unsigned char *chunk, DWORD *size,
    DWORD remaining, const char *name)
{
    if (remaining > 0)
    {
        do
        {
            *size = *reinterpret_cast<const DWORD *>(chunk + 4);
            if (strncmp(reinterpret_cast<const char *>(chunk), name, 4) == 0)
                return chunk + 8;
            remaining -= *size + 8;
            chunk += *size + 8;
        } while (remaining);
    }
    return 0;
}

int __stdcall LoadSoundEffectVoice(SoundEffectPlaybackView *voice, const char *filename)
{
    SoundEffectAssetsView &assets = reinterpret_cast<SoundEffectAssetsView &>(g_BulletSoundPlayer);
    if (!reinterpret_cast<const BgmTrackDeviceView &>(g_BulletSoundPlayer).device)
        return 0;
    if (voice->buffer)
    {
        reinterpret_cast<IUnknown *>(voice->buffer)->Release();
        voice->buffer = 0;
    }

    int i = 0;
    for (; i < static_cast<int>(voice->index); ++i)
    {
        if (SampleId(reinterpret_cast<const SoundEffectPlaybackView *>(&assets.player.voices[i])) ==
            SampleId(voice)) goto Duplicate;
    }

    while (!assets.waves[SampleId(voice)])
    {
        Sleep(10);
        if (g_SoundEffectLoadState == 2) return 0;
    }
    const unsigned char *riff = assets.waves[SampleId(voice)];
    if (strncmp(reinterpret_cast<const char *>(riff), "RIFF", 4) != 0)
    {
        AppendLog(&g_RuntimeLog.buffer, g_InvalidSoundRiff, filename);
        goto Failure;
    }
    {
        riff += 4;
        const DWORD riffSize = *reinterpret_cast<const DWORD *>(riff);
        riff += 4;
        if (strncmp(reinterpret_cast<const char *>(riff), "WAVE", 4) != 0)
        {
            AppendLog(&g_RuntimeLog.buffer, g_InvalidSoundWave, filename);
            goto Failure;
        }
        const DWORD remaining = riffSize - 12;
        riff += 4;
        DWORD chunkSize;
        const unsigned char *chunk = FindSoundWaveChunk(riff, &chunkSize, remaining, "fmt ");
        if (!chunk)
        {
            AppendLog(&g_RuntimeLog.buffer, g_InvalidSoundWave, filename);
            goto Failure;
        }
        WAVEFORMATEX format;
        memcpy(&format, chunk, sizeof(format));
        const unsigned char *samples = FindSoundWaveChunk(riff, &chunkSize, remaining, "data");
        if (!samples)
        {
            AppendLog(&g_RuntimeLog.buffer, g_InvalidSoundWave, filename);
            goto Failure;
        }

        BgmBufferDescriptor descriptor;
        memset(&descriptor, 0, sizeof(descriptor));
        descriptor.size = sizeof(descriptor);
        descriptor.flags = 0x80c8;
        descriptor.bytes = chunkSize;
        descriptor.format = &format;
        if (FAILED(assets.Device()->CreateSoundBuffer(&descriptor, &voice->buffer, 0))) goto Failure;
        void *first, *second;
        DWORD firstSize, secondSize;
        BgmSoundBufferView *buffer = voice->buffer;
        if (FAILED(buffer->vtable->lock(buffer, 0, chunkSize,
            &first, &firstSize, &second, &secondSize, 0))) goto Failure;
        memcpy(first, samples, firstSize);
        if (secondSize)
            memcpy(second, samples + firstSize, secondSize);
        buffer = voice->buffer;
        buffer->vtable->unlock(buffer, first, firstSize, second, secondSize);
    }
    ReleaseWave(assets, voice);
    TraceAudioCommand("Create Sound Buffer %s\n", filename);
    return 0;

Duplicate:
    assets.Device()->DuplicateSoundBuffer(
        reinterpret_cast<SoundEffectPlaybackView *>(&assets.player.voices[i])->buffer, &voice->buffer);
    return 0;

Failure:
    ReleaseWave(assets, voice);
    return -1;
}
