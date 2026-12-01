#include "AnimationVmUpdate.hpp"

int AnimationVmRemovalManagerView::TickActive()
{
    if (g_AnimationUpdateGate)
    {
        unsigned int flags = g_AnimationUpdateGate->flags;
        if ((flags & 5) && (flags & 2)) return 1;
    }
    return UpdateActive();
}

int AnimationVmRemovalManagerView::TickSecondary()
{
    return UpdateSecondary();
}
