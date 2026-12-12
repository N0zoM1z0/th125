#include "DebugTextOwnership.hpp"

extern "C" unsigned int __stdcall DebugTextOwnershipFocusedProbe(int operation, DebugTextOwnedStorage *self)
{
    if (operation == 0)
        return CreateDebugTextManager() != 0;
    if (operation == 1)
        ReleaseDebugTextManager();
    else if (operation == 2)
        delete self;
    else
        return self->StorageSize();
    return 0;
}
