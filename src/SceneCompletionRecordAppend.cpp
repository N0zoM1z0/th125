#include "SceneCompletionRecordOwnership.hpp"
#include <string.h>

inline CompletionRecordStorage::CompletionRecordStorage()
{
    memset(this, 0, sizeof(*this));
    owner = this;
    replayCursor = replayData;
    link.record = this;
    link.next = 0;
    link.previous = 0;
}

CompletionRecordLink *SceneCompletionOwnedRecords::AppendScene(int scene)
{
    CompletionRecordStorage *record = new CompletionRecordStorage;
    CompletionRecordLink *tail = &lists[scene];
    CompletionRecordLink *link = &record->link;
    if (tail->next)
        do { tail = tail->next; } while (tail->next);
    if (tail->next)
    {
        link->next = tail->next;
        tail->next->previous = link;
    }
    tail->next = link;
    link->previous = tail;
    ++linkCount;
    return link;
}

void CompletionRecordStorage::Detach()
{
    if (link.next)
        link.next->previous = link.previous;
    if (link.previous)
        link.previous->next = link.next;
    link.next = 0;
    link.previous = 0;
}
