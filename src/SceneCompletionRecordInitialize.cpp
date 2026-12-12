#include "SceneCompletionRecordOwnership.hpp"
#include "SceneLifecycle.hpp"
#include "GameState.hpp"
#include "RuntimeSceneState.hpp"
#include "TextSurface.hpp"
#include <string.h>

// Observed session fields whose nominal meanings are still under review.
namespace
{
struct RecordGameStateView
{
    unsigned int unknown000, value004;
    int value008;
    unsigned char unknown00c[0x1c - 0x0c];
    unsigned int value01c;
    unsigned char unknown020[0x34 - 0x20];
    int character;
    unsigned int unknown038;
    int value03c, value040, value044, value048;
    unsigned int unknown04c, unknown050;
    int scene;
    unsigned char unknown058[0x70 - 0x58];
    unsigned int value070, unknown074, value078;
    int maximum08, minimum08;
    unsigned int value084, value088;
};
typedef char RecordGameSceneOffset[(offsetof(RecordGameStateView, scene) == 0x54) ? 1 : -1];
typedef char RecordGameLastOffset[(offsetof(RecordGameStateView, value088) == 0x88) ? 1 : -1];

__forceinline ReplaySettingsSnapshotView &SessionSettings()
{
    return *reinterpret_cast<ReplaySettingsSnapshotView *>(
        reinterpret_cast<unsigned char *>(g_SceneController) + 0x24);
}

__forceinline CallbackTaskView *MakeRecordTask(SceneCompletionOwnedRecords *records,
    TaskCallback callback)
{
    CallbackTaskView *task = new CallbackTaskView;
    task->callback = callback;
    task->initialize = 0;
    task->remove = 0;
    task->context = records;
    task->flags.value = (task->flags.value & ~2u) | 1;
    return task;
}
}

int __fastcall SceneRecordCaptureTick(void *context);
int __fastcall SceneRecordPlaybackTick(void *context);
int __fastcall SceneRecordAuxiliaryTick(void *context);
int __fastcall SceneRecordDraw(void *context);

inline CompletionFileHeader::CompletionFileHeader()
{
    versionWord = 0;
    unknown08 = 0;
    unknown0c = 0;
    unknown14 = 0;
    unknown18 = 0;
    compressedSize = 0;
    unpackedSize = 0;
    magic = 0x35323174;
    version = 1;
    flags10 = 0x100;
}

inline CompletionCaptureBuffer::CompletionCaptureBuffer()
{
    memset(this, 0, sizeof(*this));
}

inline CompletionLiveRecord::CompletionLiveRecord()
{
    memset(this, 0, sizeof(*this));
}

int __stdcall InitializeSceneCompletionRecords(SceneCompletionOwnedRecords *records,
    int mode, SceneRecordSessionContext *context)
{
    RecordGameStateView &state = reinterpret_cast<RecordGameStateView &>(g_GameState);
    records->mode = mode;
    if (mode == 0)
    {
        g_SceneCompletionRecords = reinterpret_cast<SceneCompletionRecordTables *>(records);
        records->ClearScene(state.scene);
        records->currentLink = records->AppendScene(state.scene);
        records->recordHeader = new CompletionFileHeader;
        records->recordBuffer = new CompletionCaptureBuffer;
        records->live[state.scene] = new CompletionLiveRecord;
        CompletionLiveRecord *record = records->live[state.scene];
        records->recordBuffer->character = state.character;
        if (g_SceneController)
            records->recordBuffer->settings = SessionSettings();
        record->scene = static_cast<short>(state.scene);
        record->seed = g_TextRandomState.seed;
        g_TextRandomState.calls = 0;
        record->flags = (record->flags & ~1u) | (RuntimeSceneState(&g_MainRuntime).restarting & 1);
        if (RuntimeSceneState(&g_MainRuntime).restarting)
        {
            record->value030 = 0;
            record->value034 = 0;
            record->value00c = state.value004;
            record->value010 = static_cast<short>(state.value008);
            record->value014 = state.value01c;
            record->value018 = static_cast<short>(state.value03c);
            record->value01a = static_cast<short>(state.value040);
            record->value01c = static_cast<short>(state.value044);
            record->value01e = static_cast<short>(state.value048);
            record->value02c = state.value078;
            record->value038 = state.value070;
            record->value044 = state.value088;
        }
        unsigned int code = 0;
        for (int i = 0; i < 20; ++i)
        {
            record->codes[i] = code;
            code -= 0x21522153u;
        }
        CallbackTaskView *task = MakeRecordTask(records, SceneRecordCaptureTick);
        RegisterTickTask(task, 12);
        records->tickTask = task;
        task = MakeRecordTask(records, SceneRecordAuxiliaryTick);
        RegisterTickTask(task, 30);
        records->extraTask = task;
        task = MakeRecordTask(records, SceneRecordDraw);
        RegisterDrawTask(task, 61);
        records->drawTask = task;
        records->selectedScene = state.scene;
        records->frame = -1;
        return 0;
    }
    if (mode == 1)
    {
        g_SceneCompletionRecords = reinterpret_cast<SceneCompletionRecordTables *>(records);
        if (LoadSceneCompletionReplay(records, reinterpret_cast<const char *>(context)))
            return -1;
        SessionSettings() = records->recordBuffer->settings;
        CompletionReplayEntry &entry = records->replay[state.scene];
        entry.values[1] = entry.values[0];
        CompletionLiveRecord *record = reinterpret_cast<CompletionLiveRecord *>(entry.values[4]);
        entry.values[3] = entry.values[2];
        entry.values[5] = -1;
        state.character = records->recordBuffer->character;
        g_TextRandomState.seed = record->seed;
        g_TextRandomState.calls = 0;
        state.value004 = record->value00c;
        state.value008 = record->value010;
        if (state.value008 > state.maximum08)
            state.value008 = state.maximum08;
        else if (state.value008 < state.minimum08)
            state.value008 = state.minimum08;
        state.value01c = record->value014;
        state.value03c = record->value018;
        state.value040 = record->value01a;
        state.value044 = record->value01c;
        state.value048 = record->value01e;
        state.value078 = record->value02c;
        state.value070 = record->value038;
        state.value084 = reinterpret_cast<CompletionLiveRecord *>(records->replay[state.scene].values[4])->value03c;
        state.value088 = record->value044;
        CallbackTaskView *task = MakeRecordTask(records, SceneRecordPlaybackTick);
        RegisterTickTask(task, 12);
        records->tickTask = task;
        task = MakeRecordTask(records, SceneRecordAuxiliaryTick);
        RegisterTickTask(task, 30);
        records->extraTask = task;
        task = MakeRecordTask(records, SceneRecordDraw);
        RegisterDrawTask(task, 61);
        records->drawTask = task;
        records->selectedScene = -1;
        return 0;
    }
    if (mode == 2 && LoadSceneCompletionReplay(records, reinterpret_cast<const char *>(context)))
        return -1;
    return 0;
}
