#include "SceneCompletionRecordOwnership.hpp"

extern "C" void __stdcall SceneCompletionRecordOwnershipProbe(SceneCompletionOwnedRecords *records,
    CompletionReplayEntry *entry, int scene, int operation)
{
    if (operation == 0) delete records;
    else if (operation == 1) records->ClearScene(scene);
    else delete entry;
}
