#include "PlayerCameraUpdate.hpp"
#include "AnimationVmLookup.hpp"

extern "C" CameraVector *WINAPI D3DXVec3Normalize(CameraVector *out,
    const CameraVector *vector);

// One FSINCOS and two stores through the receiver, as TH12's polar pair.
void CameraVector::SetPolar(float angle, float magnitude)
{
    __asm
    {
        mov eax, this
        fld angle
        fsincos
        fmul magnitude
        fstp dword ptr [eax]
        fmul magnitude
        fstp dword ptr [eax + 4]
    }
}

void __stdcall PlayerCameraVectorLength(CameraVector *out, const CameraVector *vector, float magnitude)
{
    D3DXVec3Normalize(out, vector);
    out->x *= magnitude;
    out->y *= magnitude;
    out->z *= magnitude;
}

// Clears a stale id in place; nonzero while its VM is still alive.
int __stdcall HasPlayerCameraAnimation(AnimationVmId *id)
{
    AnimationVmView *vm = FindAnimationVm(g_AnimationManager, *id);
    if (!vm) id->value = 0;
    return vm != 0;
}
