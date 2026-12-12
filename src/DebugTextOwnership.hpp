#pragma once
#include "DebugTextLifecycle.hpp"
#include "AnimationCreation.hpp"

struct DebugTextOwnedEntry : DebugTextEntryView
{
    DebugTextOwnedEntry() { time.flags &= ~1u; }
};

// The constructor initializes 321 entries, although the active queue
// is capped at 320. The final entry's storage is retained.
struct DebugTextOwnedStorage
{
    virtual unsigned int StorageSize();
    unsigned int flags, unknown008;
    CallbackTaskView *tick, *draw;
    CreatedAnimationVmView textVm, overlayVm;
    DebugTextOwnedEntry entries[321];
    int count;
    unsigned int color, shadow, unknown1c7fc;
    float scaleX, scaleY;
    unsigned int unknown1c808, unknown1c80c, unknown1c810, unknown1c814;
    unsigned int unknown1c818, unknown1c81c, unknown1c820, unknown1c824;
    unsigned int unknown1c828, unknown1c82c, nextId;
    int defaultAdvance, frameCounter;
    AnimationDocumentView *document;
    unsigned char unknown1c840[8];
    CallbackTaskView *overlay;

    DebugTextOwnedStorage();
    ~DebugTextOwnedStorage();
};

typedef char DebugTextOwnedEntrySize[(sizeof(DebugTextOwnedEntry) == 0x164) ? 1 : -1];
typedef char DebugTextOwnedTextOffset[(offsetof(DebugTextOwnedStorage, textVm) == 0x14) ? 1 : -1];
typedef char DebugTextOwnedEntryOffset[(offsetof(DebugTextOwnedStorage, entries) == 0x98c) ? 1 : -1];
typedef char DebugTextOwnedCountOffset[(offsetof(DebugTextOwnedStorage, count) == 0x1c7f0) ? 1 : -1];
typedef char DebugTextOwnedDocumentOffset[(offsetof(DebugTextOwnedStorage, document) == 0x1c83c) ? 1 : -1];
typedef char DebugTextOwnedSize[(sizeof(DebugTextOwnedStorage) == 0x1c84c) ? 1 : -1];

DebugTextOwnedStorage *CreateDebugTextManager();
void ReleaseDebugTextManager();
