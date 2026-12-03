#include "AnimationVmPlacement.hpp"

// The paired dialog placements at 0x41C8C3 and 0x41C8D6.
extern "C" void __stdcall DialogVmPlacementProbe(const AnimationVmId *ids,
    const CameraVector *positions, unsigned int selected)
{
    SetAnimationVmPositionFromHandle(ids[0], positions[0]);
    SetAnimationVmPositionFromHandle(ids[1], positions[selected]);
}

extern "C" void __stdcall SingleVmPlacementProbe(AnimationVmId id, const CameraVector &position)
{
    SetAnimationVmPositionById(id, position);
}

extern "C" AnimationVmView *__stdcall ResolveVmPlacementProbe(AnimationVmId &id)
{
    return ResolveAnimationVmId(id);
}
