#include "SelectionCounter.hpp"

void SelectionCounterView::Save()
{
    savedIndices[historyDepth] = index;
    savedCounts[historyDepth] = count;
    ++historyDepth;
    if (historyDepth >= 16) historyDepth = 15;
    skippedCount = 0;
}

void SelectionCounterView::Restore()
{
    if (--historyDepth < 0) historyDepth = 0;
    index = savedIndices[historyDepth];
    count = savedCounts[historyDepth];
    skippedCount = 0;
}

int SelectionCounterView::Move(int delta)
{
    if (count > 0)
    {
retry:
        index += delta;
        while (index >= count)
        {
            if (wrap) index -= count;
            else index = count - 1;
        }
        while (index < 0)
        {
            if (wrap) index += count;
            else index = 0;
        }
        for (int i = 0; i < skippedCount; ++i)
            if (skippedIndices[i] == index) goto retry;
    }
    return index;
}
