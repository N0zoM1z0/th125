#include "PlayerPhotoEffects.hpp"
#include "AnimationCreation.hpp"
#include "AnimationRuntime.hpp"
#include "MainRuntime.hpp"
#include <math.h>

namespace
{
struct PhotoAnimationGeometry
{
    unsigned char unknown000[0x60];
    float width, height;
    unsigned char unknown068[0x84 - 0x68];
    float u00, v00, u10, v10, u01, v01, u11, v11;
    unsigned char unknown0a4[0x304 - 0xa4];
    D3DMATRIX transform, world, texture;
};

struct PhotoAnimationOffsets
{
    unsigned char unknown000[0x42c];
    CameraVector origin, position, offset;
};

typedef char PhotoAnimationGeometryLayout[(offsetof(PhotoAnimationGeometry, u00) == 0x84 &&
    offsetof(PhotoAnimationGeometry, transform) == 0x304 && offsetof(PhotoAnimationGeometry, texture) == 0x384) ? 1 : -1];
typedef char PhotoAnimationOffsetLayout[(offsetof(PhotoAnimationOffsets, offset) == 0x444) ? 1 : -1];

inline void ClearOffDiagonal(D3DMATRIX &matrix)
{
    matrix._12 = matrix._13 = matrix._14 = matrix._21 = matrix._23 = matrix._24 =
    matrix._31 = matrix._32 = matrix._34 = matrix._41 = matrix._42 = matrix._43 = 0.0f;
}

inline void PhotoAnimationSlotLock()
{
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[9]);
        ++g_MainRuntime.criticalDepth[9];
    }
}

inline void PhotoAnimationSlotUnlock()
{
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }
}
}

void __stdcall RefreshPhotoAnimationGeometry(AnimationVmView *vm)
{
    PhotoAnimationGeometry &view = reinterpret_cast<PhotoAnimationGeometry &>(*vm);
    AnimationSpriteView *sprite = vm->sprite;
    view.u00 = view.u01 = sprite->u0;
    view.u10 = view.u11 = sprite->u1;
    view.v00 = view.v10 = sprite->v0;
    view.v01 = view.v11 = sprite->v1;

    D3DMATRIX &transform = view.transform;
    ClearOffDiagonal(transform);
    view.texture._11 = view.texture._22 = view.texture._33 = view.texture._44 =
        transform._11 = transform._22 = transform._33 = transform._44 = 1.0f;
    ClearOffDiagonal(view.texture);
    sprite = vm->sprite;
    if (sprite->scaleX < 1.0f)
        reinterpret_cast<CreatedAnimationVmView *>(vm)->spriteIndex = 0;
    view.transform._11 = static_cast<float>(view.width * (1.0 / 256.0));
    view.transform._22 = static_cast<float>((1.0 / 256.0) * view.height);
    view.texture._11 = view.width / sprite->textureWidth * sprite->scaleX;
    view.texture._22 = view.height / sprite->textureHeight * sprite->scaleY;
    view.world = view.transform;
}

CameraVector *__stdcall PhotoAnimationPosition(CameraVector *out, AnimationVmView *vm)
{
    PhotoAnimationOffsets &p = reinterpret_cast<PhotoAnimationOffsets &>(*vm);
    CameraVector base;
    base.x = p.origin.x;
    base.x += p.position.x;
    base.y = p.origin.y;
    base.y += p.position.y;
    base.z = p.origin.z;
    base.z += p.position.z;
    CameraVector result;
    result.x = base.x + p.offset.x;
    result.y = p.offset.y + base.y;
    result.z = p.offset.z + base.z;
    *out = result;
    return out;
}

AnimationVmId __stdcall CreatePhotoAnimation(AnimationDocumentView *document, int script)
{
    PhotoAnimationSlotLock();
    ++reinterpret_cast<AnimationCreationDocumentView *>(document)->creationCount;
    CreatedAnimationVmView *vm = AllocateAnimationVm();
    CameraVector position;
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    vm->flags2 |= 2;
    vm->layer = 0;
    vm->position = position;
    InitializeDocumentAnimation(vm, document, script);
    AnimationVmId id;
    id = AppendSecondaryAnimation(vm);
    vm->flags2 &= ~0xc0u;
    PhotoAnimationSlotUnlock();
    return id;
}

AnimationVmId __stdcall CreatePhotoMarker(AnimationDocumentView *document,
    const CameraVector *position, int script)
{
    PhotoAnimationSlotLock();
    ++reinterpret_cast<AnimationCreationDocumentView *>(document)->creationCount;
    CreatedAnimationVmView *vm = AllocateAnimationVm();
    vm->flags2 |= 2;
    if (!position)
    {
        CameraVector zero;
        zero.x = 0.0f;
        zero.y = 0.0f;
        zero.z = 0.0f;
        vm->position = zero;
    }
    else
    {
        vm->position.x = position->x;
        vm->position.y = position->y;
        vm->position.z = position->z;
    }
    InitializeDocumentAnimation(vm, document, script);
    AnimationVmId id;
    id = AppendSecondaryAnimation(vm);
    vm->flags2 &= ~0xc0u;
    PhotoAnimationSlotUnlock();
    return id;
}

void __stdcall RotatePhotoVector(CameraVector *out, const CameraVector *in, float angle)
{
    const float sine = static_cast<float>(sin(static_cast<double>(angle)));
    const float cosine = static_cast<float>(cos(static_cast<double>(angle)));
    const float x = in->x * cosine - sine * in->y;
    out->y = in->x * sine + cosine * in->y;
    out->x = x;
}
