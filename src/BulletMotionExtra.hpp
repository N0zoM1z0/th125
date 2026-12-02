#pragma once
#include "BulletUpdate.hpp"

struct BulletDirection2
{
    float x, y;
    void FromAngleMagnitude(float angle, float magnitude);
};
extern "C" BulletDirection2 *__stdcall D3DXVec2Normalize(
    BulletDirection2 *out, const BulletDirection2 *value);
int __stdcall IsBulletFullyOutside(const BulletVectorView *position, float width, float height);
int __stdcall ReflectBulletLeft(BulletTransformView *bullet);
int __stdcall ReflectBulletRight(BulletTransformView *bullet);
int __stdcall ReflectBulletTop(BulletTransformView *bullet);
int __stdcall ReflectBulletBottom(BulletTransformView *bullet);
