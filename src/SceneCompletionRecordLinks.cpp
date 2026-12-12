#include "SceneCompletionRecordOwnership.hpp"
#include <new>

CompletionReplayEntry::CompletionReplayEntry()
{
    for (int i = 0; i < 6; ++i) values[i] = 0;
    link.element = 0;
    link.next = link.previous = 0;
    values[1] = values[0];
    values[3] = values[2];
    link.element = this;
    link.next = 0;
    link.previous = 0;
}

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
