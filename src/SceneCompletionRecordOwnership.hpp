#pragma once
#include "CallbackTask.hpp"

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

struct CompletionFileHeader { unsigned char data[0x24]; };
struct CompletionCaptureBuffer { unsigned char data[0x68]; };
struct CompletionLiveRecord { unsigned char data[0xa0]; };

struct SceneCompletionOwnedRecords
{
    unsigned char unknown000[8];
    CallbackTaskView *tickTask, *drawTask;
    unsigned char unknown010[8];
    CompletionFileHeader *recordHeader;
    CompletionCaptureBuffer *recordBuffer;
    CompletionLiveRecord *live[140];
    CompletionRecordLink lists[140];
    CompletionRecordLink *currentLink;
    int linkCount;
    CompletionReplayEntry replay[140];
    unsigned char unknown1c98[0xc];
    CallbackTaskView *extraTask;
    unsigned char unknown1ca8[0x1db0 - 0x1ca8];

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
