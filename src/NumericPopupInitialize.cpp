#include "NumericPopupOwnership.hpp"
#include "DebugTextOwnership.hpp"
#include "AnimationSpriteSelect.hpp"

namespace
{
__forceinline CallbackTaskView *MakePopupTask(NumericPopupOwner *owner, TaskCallback callback)
{
    CallbackTaskView *task = new CallbackTaskView;
    task->callback = callback;
    task->initialize = 0;
    task->remove = 0;
    task->context = owner;
    task->flags.value = (task->flags.value & ~2u) | 1u;
    return task;
}
}

int InitializeNumericPopup(NumericPopupOwner *owner)
{
    owner->document = reinterpret_cast<DebugTextOwnedStorage *>(g_DebugTextManager)->document;
    CallbackTaskView *task = MakePopupTask(owner, NumericPopupTickCallback);
    RegisterTickTask(task, 16);
    owner->tickTask = task;
    task = MakePopupTask(owner, NumericPopupDrawCallback);
    RegisterDrawTask(task, 44);
    owner->drawTask = task;
    CreatedAnimationVmView *vm = &owner->vm;
    AnimationDocumentView *document = owner->document;
    ResetCreatedAnimationVm(vm);
    vm->document = document;
    SelectPlayerCameraSprite(vm, document, 196);
    return 0;
}
