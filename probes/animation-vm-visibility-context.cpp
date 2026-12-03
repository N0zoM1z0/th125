#include "AnimationVmVisibility.hpp"

// Adjacent notification handles shown at 0x431647 and 0x43164F.
extern "C" void __stdcall ShowNotificationVmsProbe(const AnimationVmId *ids)
{
    ShowAnimationVm(ids[0]);
    ShowAnimationVm(ids[1]);
}

extern "C" void __stdcall HideVmProbe(const AnimationVmId &id)
{
    HideAnimationVm(id);
}
