#include "NumericPopupOwnership.hpp"

extern "C" int __stdcall NumericPopupOwnershipProbe(NumericPopupOwner *owner, CallbackTaskView *task,
    int priority, int operation)
{
    if (operation == 0) return CreateNumericPopup() != 0;
    if (operation == 1) return RegisterTickTask(task, priority);
    if (operation == 2) return RegisterDrawTask(task, priority);
    if (operation == 3) DeleteNumericPopup();
    else if (operation == 4) delete owner;
    else if (operation == 5) return NumericPopupTickCallback(owner);
    else return NumericPopupDrawCallback(owner);
    return 0;
}
