#include "RuntimeFrontOwnership.hpp"

RuntimeFrontView *CreateRuntimeFront()
{
    RuntimeFrontOwnedStorage *front = new RuntimeFrontOwnedStorage;
    if (InitializeRuntimeFront(reinterpret_cast<RuntimeFrontView *>(front)))
    {
        delete front;
        return 0;
    }
    return reinterpret_cast<RuntimeFrontView *>(front);
}
