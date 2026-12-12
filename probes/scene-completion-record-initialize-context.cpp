#include "SceneCompletionRecordOwnership.hpp"
#include "AnimationCreation.hpp"
#include "ReplaySettingsSnapshot.hpp"

extern "C" int __stdcall SceneCompletionRecordInitializeProbe(SceneCompletionOwnedRecords *records,
    CompletionRecordStorage *record, int mode, SceneRecordSessionContext *context,
    CallbackTaskView *task, int priority, const char *filename, int operation)
{
    if (operation == 0) return InitializeSceneCompletionRecords(records, mode, context);
    if (operation == 1) return CreateSceneCompletionRecords(mode) != 0;
    if (operation == 2) return RegisterTickTask(task, priority);
    if (operation == 3) return RegisterDrawTask(task, priority);
    if (operation == 4) return LoadSceneCompletionReplay(records, filename);
    if (operation == 5) return records->AppendScene(mode) != 0;
    if (operation == 6) records->ClearScene(mode);
    else record->Detach();
    return 0;
}
