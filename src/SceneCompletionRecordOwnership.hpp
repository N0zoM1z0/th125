#pragma once
#include "CallbackTask.hpp"
#include "ReplaySettingsSnapshot.hpp"

struct CompletionRecordStorage;
struct CompletionRecordLink
{
    CompletionRecordStorage *record;
    CompletionRecordLink *next, *previous;
};
struct CompletionRecordStorage
{
    unsigned char unknown000[0xa8c];
    CompletionRecordStorage *owner;
    unsigned char replayData[0xe14 - 0xa90];
    void *replayCursor;
    CompletionRecordLink link;
    CompletionRecordStorage();
    void Detach();
};

// A replay entry owns its embedded intrusive link, not the linked records.
struct CompletionReplayEntry;
struct CompletionReplayLink
{
    CompletionReplayEntry *element;
    CompletionReplayLink *next, *previous;
};
struct CompletionReplayEntry
{
    unsigned int values[6];
    CompletionReplayLink link;

    CompletionReplayEntry();
    ~CompletionReplayEntry();
};
typedef char CompletionReplayEntrySize[(sizeof(CompletionReplayEntry) == 0x24) ? 1 : -1];

struct CompletionFileHeader
{
    unsigned int magic;
    union { unsigned int versionWord; struct { unsigned short version, reserved06; }; };
    unsigned int unknown08, unknown0c, flags10, unknown14, unknown18;
    unsigned int compressedSize, unpackedSize;
    CompletionFileHeader();
};
struct CompletionCaptureBuffer
{
    unsigned char unknown000[0x18];
    ReplaySettingsSnapshotView settings;
    int unknown054, character;
    unsigned int unknown05c[3];
    CompletionCaptureBuffer();
};
struct CompletionLiveRecord
{
    short scene, seed;
    unsigned int sampleCount, unknown008, value00c;
    short value010, unknown012;
    unsigned int value014;
    short value018, value01a, value01c, value01e;
    unsigned char unknown020[0xc];
    unsigned int value02c, value030, value034, value038, value03c, unknown040, value044, unknown048;
    unsigned int codes[20], flags;
    CompletionLiveRecord();
};
typedef char CompletionFileHeaderSize[(sizeof(CompletionFileHeader) == 0x24) ? 1 : -1];
typedef char CompletionCaptureBufferSize[(sizeof(CompletionCaptureBuffer) == 0x68) ? 1 : -1];
typedef char CompletionLiveRecordSize[(sizeof(CompletionLiveRecord) == 0xa0) ? 1 : -1];
typedef char CompletionLiveRecordCodesOffset[(offsetof(CompletionLiveRecord, codes) == 0x4c) ? 1 : -1];

struct SceneCompletionOwnedRecords
{
    unsigned char unknown000[8];
    CallbackTaskView *tickTask, *drawTask;
    int mode;
    unsigned int unknown014;
    CompletionFileHeader *recordHeader;
    CompletionCaptureBuffer *recordBuffer;
    CompletionLiveRecord *live[140];
    CompletionRecordLink lists[140];
    CompletionRecordLink *currentLink;
    int linkCount;
    CompletionReplayEntry replay[140];
    unsigned char *replayPayload;
    int unknown1c9c, frame;
    CallbackTaskView *extraTask;
    int selectedScene;
    unsigned int unknown1cac;
    char replayFilename[256];

    CompletionRecordLink *AppendScene(int scene);
    void ClearScene(int scene);
    SceneCompletionOwnedRecords();
    ~SceneCompletionOwnedRecords();
};
typedef char CompletionRecordListsOffset[(offsetof(SceneCompletionOwnedRecords, lists) == 0x250) ? 1 : -1];
typedef char CompletionReplayOffset[(offsetof(SceneCompletionOwnedRecords, replay) == 0x8e8) ? 1 : -1];
typedef char CompletionExtraTaskOffset[(offsetof(SceneCompletionOwnedRecords, extraTask) == 0x1ca4) ? 1 : -1];
typedef char CompletionOwnerSize[(sizeof(SceneCompletionOwnedRecords) == 0x1db0) ? 1 : -1];

struct SceneCompletionRecordTables;
extern SceneCompletionRecordTables *g_SceneCompletionRecords;

SceneCompletionOwnedRecords *__stdcall CreateSceneCompletionRecords(int mode);

typedef char CompletionRecordSize[(sizeof(CompletionRecordStorage) == 0xe24) ? 1 : -1];
typedef char CompletionRecordLinkOffset[(offsetof(CompletionRecordStorage, link) == 0xe18) ? 1 : -1];

struct SceneRecordSessionContext;
int __stdcall InitializeSceneCompletionRecords(SceneCompletionOwnedRecords *records, int mode, SceneRecordSessionContext *context);
int __stdcall LoadSceneCompletionReplay(SceneCompletionOwnedRecords *records, const char *filename);
