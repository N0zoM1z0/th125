#pragma once
#include <stddef.h>

struct SelectionCounterView
{
    int index;
    unsigned char unknown004[4];
    int count;
    int savedIndices[16], savedCounts[16];
    int historyDepth;
    int skippedIndices[16];
    int wrap, skippedCount;

    void Save();
    void Restore();
    int Move(int delta);
};

typedef char SelectionCounterSize[(sizeof(SelectionCounterView) == 0xd8) ? 1 : -1];
typedef char SelectionCounterHistoryOffset[(offsetof(SelectionCounterView, historyDepth) == 0x8c) ? 1 : -1];
typedef char SelectionCounterSkippedOffset[(offsetof(SelectionCounterView, skippedIndices) == 0x90) ? 1 : -1];
typedef char SelectionCounterWrapOffset[(offsetof(SelectionCounterView, wrap) == 0xd0) ? 1 : -1];
