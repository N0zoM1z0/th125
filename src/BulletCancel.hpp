#pragma once
#include "BulletTransform.hpp"

int __stdcall BeginBulletCaptureRestore(BulletTransformView *bullet);
BulletTransformView *__stdcall SelectCapturedBullets(const BulletVectorView *position,
    const BulletVectorView *size, float angle);
int __stdcall CancelBulletsNear(const BulletVectorView *position, float radius);
int __stdcall CancelCullableBulletsNear(const BulletVectorView *position, float radius);
int __stdcall CancelBulletsInRectangle(const BulletVectorView *position,
    const BulletVectorView *size, float angle);
int __stdcall CountNearbyBulletPoints(const BulletVectorView *position, float radius);
int __stdcall CheckRotatedCaptureCircle(float x, float y, float width, float height,
    float angle, float bulletX, float bulletY, float radius);
