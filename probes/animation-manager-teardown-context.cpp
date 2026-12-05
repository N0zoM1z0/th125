#include "AnimationRuntime.hpp"
#include "AnimationVmRemoval.hpp"

// The game's teardown releases the manager through a pointer reference
// (SAFE_DELETE style), which leaves the global address-exposed.
template <class T> static inline void ReleaseManager(T *&manager)
{
    if (manager)
    {
        reinterpret_cast<AnimationVmRemovalManagerView *>(manager)->~AnimationVmRemovalManagerView();
        operator delete(manager);
    }
    manager = 0;
}

extern "C" void __stdcall AnimationManagerTeardownProbe()
{
    ReleaseManager(g_AnimationManager);
}
