#include "BgmCommandDispatch.hpp"
#include "BgmCommandQueue.hpp"
#include "BgmBufferRebuild.hpp"
#include "BgmClip.hpp"
#include "BgmPlayback.hpp"
#include "BgmStop.hpp"
#include "BgmTrackPrepare.hpp"
#include "BgmTrackSelect.hpp"
#include "BgmWorkerThread.hpp"
#include "BulletSoundQueue.hpp"
#include "MainRuntime.hpp"
#include "SoundEffectPlayback.hpp"

int DispatchAudioCommands()
{
    const BgmTrackSettingsView &settings = reinterpret_cast<const BgmTrackSettingsView &>(g_MainRuntime);
    BgmTrackDeviceView &audio = reinterpret_cast<BgmTrackDeviceView &>(g_BulletSoundPlayer);
    BgmFadePlayerView *volatile &publishedPlayer = g_BgmFadePlayer;
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[11]);
        ++g_MainRuntime.criticalDepth[11];
    }
    if (!audio.device)
    {
        if (g_MainRuntime.flags & 0x8000)
        {
            LeaveCriticalSection(&g_MainRuntime.criticalSections[11]);
            --g_MainRuntime.criticalDepth[11];
        }
        return 0;
    }

    BgmCommandEntry *entry = reinterpret_cast<BgmCommandQueueView &>(g_BulletSoundPlayer).entries;
    union
    {
        float fadeSeconds;
        DWORD voiceStatus;
    } scratch;
    for (;;)
    {
        int continueDispatch = 0;
        switch (entry->type)
        {
        case 8:
        {
            BgmFadePlayerView *player = publishedPlayer;
            if (player) SetBgmFadeVolume(player, g_BgmVolumePercent);
            goto Consume;
        }
        case 1:
            if (settings.bgmFlags & 0x10)
            {
                if (entry->phase != 0) goto AdvancePhase;
                ShutdownBgmWorker(reinterpret_cast<BgmWorkerView *>(&g_BulletSoundPlayer));
                const char *name = entry->name;
                PreloadBgmTrack(entry->argument, name);
                continueDispatch = 1;
                goto Consume;
            }
            {
                const char *name = entry->name;
                PreloadBgmTrack(entry->argument, name);
                continueDispatch = 1;
                goto Consume;
            }

        case 2:
        {
            int slot;
            if ((settings.bgmFlags & 0x10) && (slot = entry->argument) >= 0)
            {
                if (entry->phase == 0)
                {
                    if (LaunchBgmTrack(slot) != 0) goto Consume;
                }
                else if (entry->phase == 2)
                {
                    BgmFadePlayerView *player = publishedPlayer;
                    if (!player) goto AdvancePhase;
                    if (FAILED(PrimeBgmStream(player))) goto Consume;
                }
                else if (entry->phase == 5)
                {
                    BgmFadePlayerView *player = publishedPlayer;
                    BgmSoundBufferView *buffer = player->FirstBuffer();
                    entry->argument = player->stream->format->dataSize != 0;
                    if (FAILED(publishedPlayer->RefillBuffer(buffer, entry->argument))) goto Consume;
                }
                else if (entry->phase == 7)
                    PlayBgmLooped(publishedPlayer);
                else if (entry->phase >= 20)
                    goto Consume;
            }
            else
            {
                BgmFadePlayerView *player = publishedPlayer;
                if (!player) goto Consume;

                if (entry->phase == 0)
                    StopBgmPlayback(player, 0);
                else if (entry->phase == 1)
                {
                    if (reinterpret_cast<BgmWorkerPumpView *>(player)->pumping) break;
                    RebuildBgmBuffers(player);
                }
                else if (entry->phase == 2)
                {
                    const char *name = entry->argument >= 0 ? audio.names[entry->argument] : entry->name;
                    int index = FindBgmTrackIndex(reinterpret_cast<BgmTrackDirectoryView *>(&audio), name);
                    LoadBgmClipAt(reinterpret_cast<PausableBgmStreamView *>(publishedPlayer->stream),
                        reinterpret_cast<const BgmStreamFormatView *>(&audio.tracks[index]), 0);
                }
                else if (entry->phase == 3)
                {
                    BgmSoundBufferView *buffer = player->FirstBuffer();
                    PrimeBgmStream(player);
                    entry->argument = publishedPlayer->stream->format->dataSize != 0;
                    if (FAILED(publishedPlayer->RefillBuffer(buffer, entry->argument))) goto Consume;
                }
                else if (entry->phase == 4)
                    PlayBgmLooped(player);
                else if (entry->phase >= 7)
                    goto Consume;
            }
            goto AdvancePhase;
        }

        case 4:
        {
            BgmFadePlayerView *player = publishedPlayer;
            if (!player) goto Consume;
            if (entry->phase == 0)
                StopBgmPlayback(player, 1);
            else if (entry->phase == 1)
            {
                if (!audio.thread) goto Consume;
                PostThreadMessageA(audio.threadId, WM_QUIT, 0, 0);
            }
            else if (entry->phase == 2)
            {
                if (WaitForSingleObject(audio.thread, 0x100) != WAIT_OBJECT_0)
                {
                    PostThreadMessageA(audio.threadId, WM_QUIT, 0, 0);
                    --entry->phase;
                }
                else
                    audio.thread = 0;
            }
            else if (entry->phase == 3)
            {
                CloseHandle(audio.thread);
                CloseHandle(g_BgmWorkerWakeEvent);
                audio.thread = 0;
                player = publishedPlayer;
                if (player) player->vtable->release(player, 1);
                publishedPlayer = 0;
            }
            else if (entry->phase == 10)
                goto Consume;
            goto AdvancePhase;

        }
        case 3:
        {
            BgmFadePlayerView *player = publishedPlayer;
            if (!player) goto Consume;
            if (entry->phase == 0)
                StopBgmPlayback(player, 1);
            else if (entry->phase == 1)
                goto Consume;
            goto AdvancePhase;
        }
        case 5:
        {
            TraceAudioCommand("Sound : Fade Out Stage %d\r\n", entry->argument);
            scratch.fadeSeconds = static_cast<float>(entry->argument);
            BgmFadePlayerView *player = publishedPlayer;
            if (player)
            {
                player->fadeMode = 1;
                int frames = static_cast<int>(scratch.fadeSeconds * 60.0);
                player->fadeRemaining = frames;
                player->fadeLength = frames;
            }
            goto Consume;
        }
        case 6:
            if (settings.bgmEnabled == 1)
            {
                BgmFadePlayerView *player = publishedPlayer;
                if (reinterpret_cast<BgmWorkerPumpView *>(player)->pumping) break;
                PauseBgmPlayback(player);
            }
            goto Consume;

        case 7:
            if (settings.bgmEnabled == 1)
            {
                BgmFadePlayerView *player = publishedPlayer;
                if (reinterpret_cast<BgmWorkerPumpView *>(player)->pumping) break;
                ResumeBgmPlayback(player);
            }
            goto Consume;

        AdvancePhase:
            ++entry->phase;
            break;

        Consume:
            for (int i = 0; i < 31 && entry->type != 0; ++i, ++entry)
                *entry = entry[1];
            if (continueDispatch) continue;
            break;
        }
        break;
    }

    if (settings.effectsEnabled)
    {
        int (*panQueue)[128] = g_BulletSoundPlayer.pan;
        int *countSlot = g_BulletSoundPlayer.counts;
        int *sound = g_BulletSoundPlayer.sounds;
        do
        {
            const int index = *sound;
            if (index < 0) break;
            int count = *countSlot;
            *sound = -1;
            if (count < 0)
            {
                SoundEffectPlaybackView *voice = reinterpret_cast<SoundEffectPlaybackView *>(
                    &g_BulletSoundPlayer.voices[index]);
                voice->wasPlaying = 0;
                BgmSoundBufferView *buffer = voice->buffer;
                if (buffer)
                {
                    buffer->vtable->getStatus(buffer, &scratch.voiceStatus);
                    voice->wasPlaying = scratch.voiceStatus & 1;
                    buffer = voice->buffer;
                    buffer->vtable->stop(buffer);
                }
                *countSlot = 0;
            }
            else
            {
                LONG pan = 0;
                if (count > 0)
                {
                    const int *sample = *panQueue;
                    int remaining = count;
                    do
                    {
                        pan += *sample++;
                    } while (--remaining);
                }
                if (count != 0) pan /= count;
                SoundEffectPlaybackView *voice = reinterpret_cast<SoundEffectPlaybackView *>(
                    &g_BulletSoundPlayer.voices[index]);
                *countSlot = 0;
                PlaySoundEffectVoice(voice, pan);
            }
            ++sound;
            ++countSlot;
            ++panQueue;
        } while (countSlot != g_BulletSoundPlayer.counts + 12);
    }

    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[11]);
        --g_MainRuntime.criticalDepth[11];
    }
    return reinterpret_cast<BgmCommandQueueView &>(g_BulletSoundPlayer).entries[0].type;
}
