#include "AnimationCreation.hpp"
#include "AnimationVmLookup.hpp"
#include "AnimationVmActions.hpp"
#include "AnimationVmPlacement.hpp"
#include "AnimationTextureClear.hpp"
#include "BestShotData.hpp"
#include "BgmCommandQueue.hpp"
#include "BgmTrackPrepare.hpp"
#include "BulletUpdate.hpp"
#include "MainMenuInput.hpp"
#include "MainRuntime.hpp"
#include "ResourceFile.hpp"
#include "SceneAssets.hpp"
#include "ScenePreview.hpp"
#include "SelectionCounter.hpp"
#include <math.h>
#include <stdlib.h>
#include <string.h>

// Candidate overlay of the scene menu storage exercised by the music room.
struct MusicRoomView
{
    unsigned char unknown000[0x10];
    AnimationDocumentView *document;
    unsigned char unknown014[8];
    StageTimerView timer;
    unsigned char unknown030[0x14];
    SelectionCounterView selection;
    unsigned char unknown11c[0xea0 - 0x11c];
    int menuAnimations[0x87];
    unsigned char unknown10bc[0x14a8 - 0x10bc];
    unsigned char *commentData;
    char titles[32][64], paths[32][64], comments[32][8][64];
    AnimationVmId titlesVm[32], commentsVm[8];
    unsigned char unknown654c[0x65b0 - 0x654c];
    int trackCount, unknown65b4, firstVisible, revealed, playing, hideDescription;
    int phase, page, previousPage;
};
typedef char MusicTitleOffset[(offsetof(MusicRoomView, titles) == 0x14ac) ? 1 : -1];
typedef char MusicCommentOffset[(offsetof(MusicRoomView, commentsVm) == 0x652c) ? 1 : -1];
typedef char MusicPhaseOffset[(offsetof(MusicRoomView, phase) == 0x65c8) ? 1 : -1];

// The Japanese retail diagnostics use Shift-JIS rather than the build locale.
extern const char g_MusicCommentPath[] = "musiccmt.txt";
extern const char g_UnknownMusicTitle[] = "No.%d "
    "\x81H\x81H\x81H\x81H\x81H\x81H\x81H\x81H\x81H\x81H\x81H";
static const char kFullWidthSpace[] = "\x81@";
static const char kTrackNotPlayed[] =
    "\x81@\x81@\x81\x96\x81\x96\x91I\x91\xf0\x82\xb5\x82\xbd\x8b\xc8\x82\xcd"
    "\x82\xdc\x82\xbe\x83Q\x81[\x83\x80\x92\x86\x82\xc5\x8d\xc4\x90\xb6\x82\xb3"
    "\x82\xea\x82\xc4\x82\xa2\x82\xdc\x82\xb9\x82\xf1\x81\x96\x81\x96";
static const char kSpoilerWarning[] =
    "\x81@\x81@\x81@\x81@\x8b\xc8\x82\xcc\x83R\x83\x81\x83\x93\x83g\x82\xaa"
    "\x83l\x83^\x83o\x83\x8c\x82\xc9\x82\xc8\x82\xe9\x8b\xb0\x82\xea\x82\xaa"
    "\x82\xa0\x82\xe8\x82\xdc\x82\xb7\x81\x42";
static const char kPlayAnyway[] =
    "\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x82\xbb\x82\xea\x82\xc5"
    "\x82\xe0\x8d\xc4\x90\xb6\x82\xb5\x82\xdc\x82\xb7\x82\xa9\x81H";
static const char kConfirmAgain[] =
    "\x81@\x81@\x81@\x8d\xc4\x90\xb6\x82\xb5\x82\xbd\x82\xa2\x95\xfb\x82\xcd"
    "\x81\x41\x82\xe0\x82\xa4\x88\xea\x93x\x8c\x88\x92\xe8\x83{\x83^\x83\x93"
    "\x82\xf0\x89\x9f\x82\xb5\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2\x81\x42";
static const char kMoveAway[] =
    "\x81@\x81@\x81@\x8d\xc4\x90\xb6\x82\xb5\x82\xbd\x82\xad\x82\xc8\x82\xa2"
    "\x95\xfb\x82\xcd\x81\x41\x83J\x81[\x83\\\x83\x8b\x82\xf0\x88\xda\x93\xae"
    "\x82\xb5\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2\x81\x42";
const char *g_HiddenMusicDescription[8] = {
    kFullWidthSpace, kTrackNotPlayed, " ", kSpoilerWarning, kPlayAnyway,
    kFullWidthSpace, kConfirmAgain, kMoveAway
};

static __forceinline AnimationDocumentView *MenuTextDocument()
{
    return *reinterpret_cast<AnimationDocumentView **>(
        reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0x588);
}

static __forceinline unsigned char &TrackPlayed(int i)
{
    return reinterpret_cast<unsigned char *>(g_ScoreData)[0x20 + i];
}

static __forceinline BgmCommandQueueView *MusicRoomBgmQueue()
{
    return reinterpret_cast<BgmCommandQueueView *>(&g_BulletSoundPlayer);
}

static __forceinline bool ShouldStopCurrentMusic()
{
    return (reinterpret_cast<const BgmTrackSettingsView &>(g_MainRuntime).bgmFlags & 0x10) != 0;
}

int __stdcall PrepareMusicRoomTrack(int track, const char *path)
{
    char wavePath[256];
    strcpy(wavePath, path);
    char *ext = strrchr(wavePath, '.');
    ext[1] = 'w';
    ext[2] = 'a';
    ext[3] = 'v';
    EnqueueBgmCommand(MusicRoomBgmQueue(), 1, wavePath, track);
    return 1;
}

int __stdcall StartMusicRoomTrack(int track, int unlockIndex)
{
    if (ShouldStopCurrentMusic()) EnqueueBgmCommand(MusicRoomBgmQueue(), 4, "dummy", 0);
    EnqueueBgmCommand(MusicRoomBgmQueue(), 2, "dummy", track);
    TrackPlayed(unlockIndex) = 1;
    return 0;
}

static __forceinline void ResetMusicRoomTimer(StageTimerView &time)
{
    if (!(time.flags & 1))
    {
        time.current = 0;
        time.previous = -999999;
        time.fraction = 0.0f;
        time.scale = &g_AnimationTimeScale;
        time.flags |= 1;
    }
    time.current = 0;
    time.fraction = 0.0f;
    time.previous = -1;
}

void __stdcall SetMusicRoomPhase(MusicRoomView *room, int phase)
{
    room->phase = phase;
    ResetMusicRoomTimer(room->timer);
}

void __stdcall ReturnToSceneMenuPage(MusicRoomView *room, int page)
{
    room->previousPage = room->page;
    room->page = page;
    room->phase = 0;
    ResetMusicRoomTimer(room->timer);
}

unsigned char *__stdcall SkipMusicRoomLine(unsigned char *line, int *remaining)
{
    while (*line != '\n' && *line != '\r')
    {
        int count = *remaining;
        if (!count) return line;
        --count;
        ++line;
        *remaining = count;
    }
    if (*remaining)
    {
        while (*line == '\n' || *line == '\r')
        {
            const int count = *remaining;
            if (!count) return line;
            ++line;
            *remaining = count - 1;
        }
    }
    return line;
}

unsigned char *__stdcall ReadMusicRoomLine(unsigned char *line, int *remaining, char *result)
{
    unsigned char *end = line;
    while (*end != '\n' && *end != '\r' && *remaining)
    {
        ++end;
        --*remaining;
    }
    if (*remaining)
    {
        *end = 0;
        strcpy(result, reinterpret_cast<const char *>(line));
        ++end;
        --*remaining;
        while ((*end == '\n' || *end == '\r') && *remaining)
        {
            ++end;
            --*remaining;
        }
    }
    return end;
}

static __forceinline void ResetMusicTrackSelection(SelectionCounterView &selection, int count)
{
    selection.count = count;
    if (selection.count == 0)
        selection.index = 0;
    else if (selection.count < 1)
        selection.index = selection.count - 1;
    else
        selection.index = 0;
}

static __forceinline void RevealMusicDescription(MusicRoomView *room)
{
    if (room->timer.current % 2 == 0 && room->revealed < 8)
    {
        AnimationVmView *vm = ResolveAnimationVmId(room->commentsVm[room->revealed]);
        if (!TrackPlayed(room->playing) && room->hideDescription)
            vm->FormatText(0x8080ff, 0, 0, 0, 0, g_HiddenMusicDescription[room->revealed]);
        else
            vm->FormatText(0xffffff, 0, 0, 0, 0, room->comments[room->playing][room->revealed]);
        SignalBulletAnimation(reinterpret_cast<CreatedAnimationVmView *>(vm), 2);
        ++room->revealed;
    }
}

static __forceinline bool MusicRoomMovePressed(unsigned int direction)
{
    // Sample repeat again for the second direction after the selection move.
    const volatile unsigned int &repeat = g_MainMenuInput.repeated;
    return (g_MainMenuInput.pressed & direction) || (repeat & direction);
}

static __forceinline void ShowMusicRoomRow(MusicRoomView *room, AnimationVmView *vm, int row)
{
    if (row >= room->firstVisible && row < room->firstVisible + 10)
        vm->flags |= 2;
    else
        vm->flags &= ~2u;
}

static __forceinline void MoveMusicRoomRow(MusicRoomView *room, AnimationVmView *vm,
    BulletVectorView &target, int i, bool reposition)
{
    CameraVector &origin = reinterpret_cast<CreatedAnimationVmView *>(vm)->origin;
    if (i == room->selection.index) target.x -= 4.0;
    if (reposition && !(fabsf(origin.y - target.y) < 40.0f))
    {
        origin.x = target.x;
        origin.y = target.y;
        origin.z = target.z;
    }
    else
        SetBulletEffectTween(vm, reinterpret_cast<const BulletVectorView *>(&origin), &target, 4, 0);
    if (i == room->selection.index) target.x += 4.0;
    target.y += 20.0;
    short interrupt = i == room->selection.index ? 2 : 3;
    if (vm->interruptCallback) vm->interruptCallback(vm, interrupt);
    vm->pendingInterrupt = interrupt;
}

int __stdcall UpdateMusicRoom(MusicRoomView *room)
{
    switch (room->phase)
    {
    case 0:
        if (room->timer.current == 1)
        {
            ResetMusicTrackSelection(room->selection, 6);
            CreateSceneAnimation(reinterpret_cast<SceneAssetsView *>(room), 0x82);
            CreateSceneAnimation(reinterpret_cast<SceneAssetsView *>(room), 0x86);
            ClearAnimationTexture(MenuTextDocument()->textures);
            ClearAnimationTexture(room->document->textures + 13);
            int remaining;
            unsigned char *line = LoadResourceFile(g_MusicCommentPath,
                reinterpret_cast<unsigned int *>(&remaining), 0);
            room->commentData = line;
            if (!line) goto leave;
            int count = 0;
            while (remaining > 0)
            {
                if (*line == '@')
                {
                    line = ReadMusicRoomLine(line + 1, &remaining, room->paths[count]);
                    line = ReadMusicRoomLine(line, &remaining, room->titles[count]);
                    for (int i = 0; i < 8; ++i)
                        line = ReadMusicRoomLine(line, &remaining, room->comments[count][i]);
                    ++count;
                }
                else
                    line = SkipMusicRoomLine(line, &remaining);
            }
            ResetMusicTrackSelection(room->selection, count);
            room->trackCount = count;
            room->firstVisible = 0;
            for (int i = 0; i < 8; ++i)
                room->commentsVm[i] = CreateDocumentAnimation(MenuTextDocument(), i + 0x29, 0x17, 0, 0);
            room->revealed = 0;
            room->playing = 0;
            room->hideDescription = 0;
        }
        if (room->timer.current < 10)
        {
            BulletVectorView place = {64.0f, static_cast<float>(96.0 - room->firstVisible * 20.0
                + (room->timer.current * 40 - 40)), 0.0f};
            for (int i = room->timer.current * 2 - 2; i < room->timer.current * 2; ++i)
            {
                if (i >= room->trackCount) break;
                AnimationVmId id = CreateDocumentAnimation(room->document, i + 0x6b, 0x17, 0, 0);
                room->titlesVm[i] = id;
                AnimationVmView *vm = FindAnimationVm(g_AnimationManager, id);
                if (!vm) room->titlesVm[i] = 0;
                if (TrackPlayed(i))
                    vm->FormatText(0xffffff, 0, 0, 0, 0, room->titles[i]);
                else
                    vm->FormatText(0xffffff, 0, 0, 0, 0, g_UnknownMusicTitle, i + 1);
                ShowMusicRoomRow(room, vm, i);
                MoveMusicRoomRow(room, vm, place, i, false);
            }
        }
        if (room->timer.current >= 10)
        {
            room->phase = 1;
            ResetMusicRoomTimer(room->timer);
        }
        break;
    case 1:
        RevealMusicDescription(room);
        if (room->timer.current > 4) SetMusicRoomPhase(room, 2);
        break;
    case 2:
        RevealMusicDescription(room);
        room->selection.previous = room->selection.index;
        if (MusicRoomMovePressed(8)) room->selection.Move(-1);
        if (MusicRoomMovePressed(0x10)) room->selection.Move(1);
        if (room->selection.previous != room->selection.index)
        {
            g_BulletSoundPlayer.Play(10);
            if (room->selection.index < room->firstVisible)
                room->firstVisible = room->selection.index;
            else if (room->selection.index >= room->firstVisible + 10)
                room->firstVisible = room->selection.index - 9;
            BulletVectorView place = {64.0f, static_cast<float>(96.0 - room->firstVisible * 20.0), 0.0f};
            for (int i = 0; i < room->trackCount; ++i)
            {
                AnimationVmView *vm = FindAnimationVm(g_AnimationManager, room->titlesVm[i]);
                if (!vm) room->titlesVm[i] = 0;
                ShowMusicRoomRow(room, vm, i);
                MoveMusicRoomRow(room, vm, place, i, true);
            }
            if (room->revealed > 7) room->hideDescription = 0;
        }
        if (g_MainMenuInput.pressed & 0x80001)
        {
            for (int i = 0; i < 8; ++i) SetAnimationInterruptById(room->commentsVm[i], 3);
            room->playing = room->selection.index;
            room->revealed = 0;
            ResetMusicRoomTimer(room->timer);
            if (!TrackPlayed(room->playing) && !room->hideDescription)
            {
                EnqueueBgmCommand(MusicRoomBgmQueue(), ShouldStopCurrentMusic() ? 4 : 3, "dummy", 0);
                room->hideDescription = 1;
            }
            else
            {
                PrepareMusicRoomTrack(0, room->paths[room->selection.index]);
                if (ShouldStopCurrentMusic()) EnqueueBgmCommand(MusicRoomBgmQueue(), 4, "dummy", 0);
                EnqueueBgmCommand(MusicRoomBgmQueue(), 2, "dummy", 0);
                TrackPlayed(0) = 1;
                room->hideDescription = 0;
            }
            return 0;
        }
        if (!(g_MainMenuInput.pressed & 0x8000006)) break;
    leave:
        if (room->commentData)
        {
            free(room->commentData);
            room->commentData = 0;
        }
        room->commentData = 0;
        room->selection.Restore();
        for (int i = 0; i < room->trackCount; ++i) SetAnimationInterruptById(room->titlesVm[i], 1);
        for (int i = 0; i < 8; ++i) SetAnimationInterruptById(room->commentsVm[i], 1);
        room->phase = 3;
        ResetMusicRoomTimer(room->timer);
        break;
    case 3:
        if (room->timer.current > 9)
        {
            room->selection.Restore();
            g_BulletSoundPlayer.Play(9);
            SetAnimationInterruptById(room->menuAnimations[0x82], 1);
            SetAnimationInterruptById(room->menuAnimations[0x86], 1);
            ReturnToSceneMenuPage(room, 1);
            PrepareMusicRoomTrack(0, "bgm/th125_00.wav");
            StartMusicRoomTrack(0, 0);
            room->selection.Restore();
        }
        break;
    }
    return 0;
}
