#include "SceneCompletionRecordOwnership.hpp"
extern "C" SceneCompletionOwnedRecords *__stdcall SceneCompletionRecordFactoryProbe(
    SceneCompletionOwnedRecords *records, CompletionReplayEntry *entry, int scene, int operation)
{
    if (operation == 0) return CreateSceneCompletionRecords(scene);
    if (operation == 1) delete records;
    else if (operation == 2) records->ClearScene(scene);
    else delete entry;
    return 0;
}
