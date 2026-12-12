#include "DebugTextOwnership.hpp"

extern "C" int __stdcall DebugTextInitializeProbe(DebugTextManagerView *self, int operation)
{
    if (operation == 0)
        return CreateDebugTextManager() ? 1 : 0;
    if (operation == 1)
        return InitializeDebugTextManager(self);
    if (operation == 2)
    {
        ReleaseDebugTextManager();
        return 0;
    }
    return DebugTextTickCallback(self);
}
