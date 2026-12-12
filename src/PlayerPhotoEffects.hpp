#pragma once
#include <d3d9.h>

struct AnimationDocumentView;
struct AnimationVmId;
struct AnimationVmView;
struct CameraVector;
struct PhotoCameraView;

AnimationVmId __stdcall CreatePhotoAnimation(AnimationDocumentView *document, int script);
AnimationVmId __stdcall CreatePhotoMarker(AnimationDocumentView *document, const CameraVector *position, int script);
void __stdcall RefreshPhotoAnimationGeometry(AnimationVmView *vm);
CameraVector *__stdcall PhotoAnimationPosition(CameraVector *out, AnimationVmView *vm);
void __stdcall RotatePhotoVector(CameraVector *out, const CameraVector *in, float angle);
void __stdcall FillPhotoTriangle(PhotoCameraView *camera, const CameraVector *a,
    const CameraVector *b, const CameraVector *c, int value, D3DLOCKED_RECT *locked);
