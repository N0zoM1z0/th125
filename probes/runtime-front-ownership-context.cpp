#include "RuntimeFrontOwnership.hpp"

extern "C" RuntimeFrontView *__stdcall RuntimeFrontOwnershipProbe(RuntimeFrontOwnedStorage *front,
    RuntimeOwnedThread *thread, int operation)
{
    if (operation == 0) return CreateRuntimeFront();
    if (operation == 1) delete front;
    else if (operation == 2) delete thread;
    return 0;
}
