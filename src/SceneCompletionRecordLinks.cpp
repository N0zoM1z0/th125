#include "SceneCompletionRecordOwnership.hpp"
#include <new>

CompletionReplayEntry::~CompletionReplayEntry()
{
    if (link.next) link.next->previous = link.previous;
    if (link.previous) link.previous->next = link.next;
    link.next = 0;
    link.previous = 0;
}

void SceneCompletionOwnedRecords::ClearScene(int scene)
{
    CompletionRecordLink *link = lists[scene].next;
    while (link)
    {
        CompletionRecordLink *next = link->next;
        CompletionRecordStorage *record = link->record;
        if (record)
        {
            if (record->link.next)
                record->link.next->previous = record->link.previous;
            if (record->link.previous)
                record->link.previous->next = record->link.next;
            record->link.next = 0;
            record->link.previous = 0;
            ::operator delete(record);
        }
        link = next;
    }
}
