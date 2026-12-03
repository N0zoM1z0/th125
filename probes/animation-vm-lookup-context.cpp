#include "AnimationVmLookup.hpp"

extern "C" AnimationVmView *__stdcall AnimationVmLookupProbe(AnimationManagerView *manager, int id)
{
    return FindAnimationVm(manager, id);
}
