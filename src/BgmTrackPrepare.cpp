#include "BgmTrackPrepare.hpp"
#include "BgmMemoryPlayer.hpp"
#include "BgmTrackSelect.hpp"
#include "BgmWorkerThread.hpp"
#include "BulletSoundQueue.hpp"
#include "MainRuntime.hpp"
#include "RuntimeCritical.hpp"
#include <stdlib.h>
#include <string.h>

namespace
{
__forceinline const BgmStreamFormatView *TrackFormat(const BgmTrackDeviceView &audio, int index)
{
    return reinterpret_cast<const BgmStreamFormatView *>(&audio.tracks[index]);
}

inline DWORD PreloadedBytes(const BgmStreamFormatView *format)
{
    // The archive stores the preload length separately from loop and play size.
    return *reinterpret_cast<const DWORD *>(format->unknown014);
}

__forceinline bool IsBgmLaunchEnabled(const BgmTrackSettingsView &settings, const BgmTrackDeviceView &audio)
{
    return settings.bgmEnabled && audio.ready;
}

__forceinline void EnterPreloadSection()
{
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[2]);
        ++g_MainRuntime.criticalDepth[2];
    }
}

__forceinline void LeavePreloadSection()
{
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[2]);
        --g_MainRuntime.criticalDepth[2];
    }
}
}

// Same shape as TH12's exact prepared-music loader: the track record is
// re-read through the table pointer at every use, and the slot cache is
// published record-first after the read.
int __stdcall PreloadBgmTrack(int slot, const char *name)
{
    BgmTrackDeviceView &audio = reinterpret_cast<BgmTrackDeviceView &>(g_BulletSoundPlayer);
    const BgmTrackSettingsView &settings = reinterpret_cast<const BgmTrackSettingsView &>(g_MainRuntime);
    if (audio.trackAllocations[slot] && strcmp(name, audio.names[slot]) == 0)
        return 0;

    strcpy(audio.names[slot], name);
    if (!(settings.bgmFlags & 0x10) || !audio.device)
        return 0;

    if (audio.trackAllocations[slot])
    {
        free(audio.trackAllocations[slot]);
        audio.trackAllocations[slot] = 0;
    }
    TraceAudioCommand("Streming BGM PreLoad %d\r\n", slot);
    EnterPreloadSection();

    HANDLE file = CreateFileA(audio.archivePath, GENERIC_READ, FILE_SHARE_READ, 0,
        OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN, 0);
    if (file == INVALID_HANDLE_VALUE)
    {
        TraceAudioCommand("error : bgmfile is not find %s\r\n", audio.archivePath);
        LeavePreloadSection();
        return -1;
    }

    int index = FindBgmTrackIndex(reinterpret_cast<BgmTrackDirectoryView *>(&audio), name);
    SetFilePointer(file, TrackFormat(audio, index)->dataOffset, 0, FILE_BEGIN);
    unsigned char *pcm = static_cast<unsigned char *>(malloc(PreloadedBytes(TrackFormat(audio, index))));
    if (!pcm)
    {
        CloseHandle(file);
        TraceAudioCommand("error : bgmfile is not find %s\r\n", audio.archivePath);
        LeaveRuntimeCriticalSection(&g_MainRuntime, 2);
        return -1;
    }
    DWORD read;
    ReadFile(file, pcm, PreloadedBytes(TrackFormat(audio, index)), &read, 0);
    CloseHandle(file);
    LeaveRuntimeCriticalSection(&g_MainRuntime, 2);
    audio.formats[slot] = TrackFormat(audio, index);
    audio.trackAllocations[slot] = pcm;
    audio.pcm[slot] = pcm;
    audio.pcmBytes[slot] = PreloadedBytes(audio.formats[slot]);
    return 0;
}

int __stdcall LaunchBgmTrack(int slot)
{
    BgmTrackDeviceView &audio = reinterpret_cast<BgmTrackDeviceView &>(g_BulletSoundPlayer);
    const BgmTrackSettingsView &settings = reinterpret_cast<const BgmTrackSettingsView &>(g_MainRuntime);
    if (!audio.device) return -1;
    if (!IsBgmLaunchEnabled(settings, audio)) return -1;
    if (!(settings.bgmFlags & 0x10))
        return SelectBgmTrackByName(audio.names[slot]);
    if (!audio.trackAllocations[slot])
        return -1;

    TraceAudioCommand("Streming BGM Load no %d\r\n", slot);
    const unsigned char *format = reinterpret_cast<const unsigned char *>(audio.formats[slot]);
    const DWORD blockAlign = *reinterpret_cast<const WORD *>(format + 0x2c);
    const DWORD sampleRate = *reinterpret_cast<const DWORD *>(format + 0x24);
    DWORD segmentSize = (sampleRate * blockAlign * 4) / 16;
    HANDLE volatile &wake = g_BgmWorkerWakeEvent;
    wake = CreateEventA(0, FALSE, FALSE, 0);
    audio.thread = CreateThread(0, 0, RunBgmWorkerThread, settings.threadContext, 0, &audio.threadId);
    segmentSize -= segmentSize % blockAlign;
    if (FAILED(audio.device->CreateMemoryBgmPlayer(reinterpret_cast<CStreamingSound **>(&g_BgmFadePlayer),
        audio.pcm[slot], audio.pcmBytes[slot], audio.formats[slot], GUID_NULL, 16,
        segmentSize, wake)))
        return -1;
    audio.activeTrack = slot;
    return 0;
}
