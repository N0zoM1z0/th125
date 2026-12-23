#pragma once

// The game's three-component vector has the shape of D3DXVECTOR3: a plain
// base struct, and a derived class with user-provided constructors and
// operators. Both properties are visible in the generated code (stack slot
// assignment and member-wise versus block copies).
struct CameraVectorData
{
    float x, y, z;
};

struct CameraVector : CameraVectorData
{
    CameraVector() {}
    CameraVector(float fx, float fy, float fz);

    CameraVector &operator+=(const CameraVector &v);
    CameraVector &operator-=(const CameraVector &v);
    CameraVector &operator*=(float f);
    CameraVector operator+(const CameraVector &v) const;
    CameraVector operator-(const CameraVector &v) const;
    CameraVector operator*(float f) const;
    friend CameraVector operator*(float f, const CameraVector &v);

    void SetPolar(float angle, float magnitude);
};

__forceinline CameraVector::CameraVector(float fx, float fy, float fz) { x = fx; y = fy; z = fz; }
__forceinline CameraVector &CameraVector::operator+=(const CameraVector &v)
{
    x += v.x; y += v.y; z += v.z;
    return *this;
}
__forceinline CameraVector &CameraVector::operator-=(const CameraVector &v)
{
    x -= v.x; y -= v.y; z -= v.z;
    return *this;
}
__forceinline CameraVector &CameraVector::operator*=(float f)
{
    x *= f; y *= f; z *= f;
    return *this;
}
__forceinline CameraVector CameraVector::operator+(const CameraVector &v) const { return CameraVector(x + v.x, y + v.y, z + v.z); }
__forceinline CameraVector CameraVector::operator-(const CameraVector &v) const { return CameraVector(x - v.x, y - v.y, z - v.z); }
__forceinline CameraVector CameraVector::operator*(float f) const { return CameraVector(x * f, y * f, z * f); }
__forceinline CameraVector operator*(float f, const CameraVector &v) { return CameraVector(f * v.x, f * v.y, f * v.z); }
