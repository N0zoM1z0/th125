#include "RuntimeFront.hpp"
#include "RuntimeSurfaces.hpp"

extern "C" int __stdcall RuntimeFrontInitializeProbe(RuntimeFrontView *front, int operation, int priority)
{
    if (operation == 0) return InitializeRuntimeFront(front);
    if (operation == 1) return RuntimeFrontTickCallback(front);
    if (operation == 2) return RuntimeFrontDrawCallback(front);
    if (operation == 3) return LoadRuntimeFrontDocuments();
    if (operation == 4) return LoadRuntimeFrontResources();
    if (operation == 5) return RegisterTickTask(front->tickTask, priority);
    return RegisterDrawTask(front->drawTask, priority);
}
