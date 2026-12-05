#include "PlayerCameraUpdate.hpp"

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
