int __stdcall PlayerCameraFrameContainsCircle(float x, float y, float width, float height,
    float angle, float pointX, float pointY, float radius);

extern "C" int __stdcall PhotoFrameContainmentProbe(float x, float y, float width, float height,
    float angle, float pointX, float pointY, float radius)
{
    return PlayerCameraFrameContainsCircle(x, y, width, height, angle, pointX, pointY, radius);
}
