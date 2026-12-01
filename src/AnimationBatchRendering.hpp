#pragma once
#include "AnimationRuntime.hpp"

// Partial view of the same manager rooted at g_AnimationManager (0x4D0CB4).
struct AnimationDrawBatchView
{
    unsigned char unknown000[0xac];
    unsigned int drawCalls;
    unsigned char unknown0b0[0x4bd644 - 0xb0];
    unsigned int unknown4bd644;
    unsigned char state648, state649, state64a, state64b;
    unsigned char unknown4bd64c[3], textureStageMode;
    unsigned int unknown4bd650;
    unsigned char unknown4bd654[0x4bd6a8 - 0x4bd654];
    unsigned int pendingQuads;
    unsigned char unknown4bd6ac[0x83d6ac - 0x4bd6ac];
    void *batchBase, *batchBegin;

    void Flush();
};

typedef char AnimationBatchDrawCallsOffset[(offsetof(AnimationDrawBatchView, drawCalls) == 0xac) ? 1 : -1];
typedef char AnimationBatchStageModeOffset[(offsetof(AnimationDrawBatchView, textureStageMode) == 0x4bd64f) ? 1 : -1];
typedef char AnimationBatchPendingOffset[(offsetof(AnimationDrawBatchView, pendingQuads) == 0x4bd6a8) ? 1 : -1];
typedef char AnimationBatchBeginOffset[(offsetof(AnimationDrawBatchView, batchBegin) == 0x83d6b0) ? 1 : -1];
typedef char AnimationBatchViewSize[(sizeof(AnimationDrawBatchView) == 0x83d6b4) ? 1 : -1];
