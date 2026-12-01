#include "PlayerLifecycle.hpp"
#include <new>

extern "C" PlayerSystemView *__stdcall PlayerConstructProbe(void *memory)
{
    return new (memory) PlayerSystemView;
}
