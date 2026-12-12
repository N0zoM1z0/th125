#include "SceneCompletionRecordOwnership.hpp"

extern "C" CompletionRecordLink *__stdcall SceneCompletionRecordAppendProbe(
    SceneCompletionOwnedRecords *records, CompletionRecordStorage *record, int scene, int operation)
{
    if (operation == 0)
        return records->AppendScene(scene);
    record->Detach();
    return &record->link;
}
