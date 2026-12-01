#include "AnimationManagerConstruct.hpp"
#include <new>

extern "C" AnimationVmRemovalManagerView *__stdcall AnimationManagerConstructProbe(
    void *memory)
{
    return new (memory) AnimationVmRemovalManagerView;
}
