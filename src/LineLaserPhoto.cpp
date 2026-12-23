#include "LineLaserPhoto.hpp"
#include "LaserManagerLifecycle.hpp"
#include "PlayerCameraUpdate.hpp"
#include "AnimationVmLookup.hpp"
#include "BulletCancel.hpp"
#include "LaserRibbonVector.hpp"
#include "AngleMath.hpp"
#include <math.h>

namespace
{
struct PhotoLaserMotion
{
    unsigned char unknown000[0x50];
    CameraVector origin, velocity;
    float angle, length, width, speed;
};
struct PhotoLaserTarget
{
    unsigned char unknown000[0x11f4];
    CameraVector position;
    unsigned char unknown1200[0x12a0 - 0x1200];
    AnimationVmId animationId;
};

typedef char PhotoLaserLengthOffset[(offsetof(PhotoLaserMotion, length) == 0x6c) ? 1 : -1];
typedef char PhotoLaserMotionOffset[(offsetof(PhotoLaserMotion, speed) == 0x74) ? 1 : -1];
typedef char PhotoLaserTargetIdOffset[(offsetof(PhotoLaserTarget, animationId) == 0x12a0) ? 1 : -1];

__forceinline AnimationVmView *FindPhotoAnimation(AnimationVmId *id)
{
    AnimationVmView *vm = FindAnimationVm(g_AnimationManager, *id);
    if (!vm) id->value = 0;
    return vm;
}
struct PhotoPlanePoint
{
    float x, y, z;
    PhotoPlanePoint() {}
    PhotoPlanePoint(float xValue, float yValue) : x(xValue), y(yValue) {}
    __forceinline void Rotate(float sine, float cosine)
    {
        float rotated = cosine * x - y * sine;
        y = sine * x + y * cosine;
        x = rotated;
    }
    __forceinline void operator+=(const CameraVector &step)
    {
        x = step.x + x;
        y = step.y + y;
    }
};
__forceinline PhotoPlanePoint RotatePhotoPlane(const PhotoPlanePoint &point, float sine, float cosine)
{
    PhotoPlanePoint result;
    result.x = cosine * point.x - point.y * sine;
    result.y = sine * point.x + point.y * cosine;
    return result;
}
__forceinline CameraVector SumPhotoPosition(const CameraVector &origin, const CameraVector &offset)
{
    CameraVector result;
    result.x = origin.x + offset.x;
    result.y = origin.y + offset.y;
    result.z = static_cast<float>(origin.z + 0.0);
    return result;
}
}

// Count samples in the rotated photograph without retiring the beam.
// The independent target-overlap test contributes the blocking flag.
int LineLaserPhotoView::ScorePhoto(const CameraVector *center,
    const CameraVector *extent, float angle, int rewards, int respectProtection,
    int *blocked)
{
    if (respectProtection && base.captureGate) return 0;

    PhotoLaserMotion &motion = *reinterpret_cast<PhotoLaserMotion *>(&base);
    float distance = 8.0f;
    int hits = 0;
    PhotoPlanePoint relative(motion.origin.x - center->x, motion.origin.y - center->y);
    float sine = sinf(angle);
    float cosine = cosf(angle);
    PhotoPlanePoint rotated = relative;
    rotated.Rotate(sine, cosine);

    LaserRibbonVectorView localStep;
    localStep.FromAngleMagnitude(NormalizeAngle(motion.angle + angle), 8.0f);
    PhotoPlanePoint halfSize(static_cast<float>(extent->x * 0.5),
        static_cast<float>(extent->y * 0.5));
    rotated += localStep;
    localStep.z = 0.0f;
    localStep += localStep;

    LaserRibbonVectorView step;
    step.FromAngleMagnitude(motion.angle, 8.0f);
    step.z = 0.0f;
    CameraVector at;
    at = motion.origin + CameraVector(step.x, step.y, 0.0f);
    step += step;

    unsigned char selected[256];
    int mark = 0;
    if (16.0 <= static_cast<double>(motion.length))
    {
        float left = -halfSize.x;
        do
        {
            if (!*blocked && g_PlayerCameraEnemies->target)
            {
                PhotoLaserTarget *target = reinterpret_cast<PhotoLaserTarget *>(g_PlayerCameraEnemies->target);
                AnimationSpriteView *height = FindPhotoAnimation(&target->animationId)->sprite;
                target = reinterpret_cast<PhotoLaserTarget *>(g_PlayerCameraEnemies->target);
                AnimationSpriteView *width = FindPhotoAnimation(&target->animationId)->sprite;
                target = reinterpret_cast<PhotoLaserTarget *>(g_PlayerCameraEnemies->target);
                if (CheckRotatedCaptureCircle(target->position.x, target->position.y,
                        static_cast<float>(width->width * 0.75),
                        static_cast<float>(height->height * 0.75),
                        0.0f, at.x, at.y, 8.0f))
                    *blocked = 1;
            }
            if (!(rotated.x < left) && !(halfSize.x < rotated.x) &&
                !(rotated.y < -halfSize.y) && !(halfSize.y < rotated.y))
            {
                selected[mark] = 1;
                int score = 15;
                ++hits;
                if (motion.speed >= 12.0f)
                    score = 45;
                else if (motion.speed >= 4.0f && motion.speed < 12.0f)
                    score = static_cast<int>(((motion.speed - 4.0) * 0.125 * 2.0 + 1.0) * 15.0);
                if (motion.width >= 96.0f)
                    score = static_cast<int>(score + 3.0 + 1.0);
                else if (motion.width >= 16.0f && motion.width < 96.0f)
                    score = static_cast<int>((motion.width - 16.0) / 80.0 * 3.0 + score + 1.0);
                g_PlayerCameraLaserScore->photoPoints += score;
            }
            ++mark;
            at.x += step.x;
            at.y += step.y;
            rotated += localStep;
            distance += 16.0;
        } while (distance + 8.0 <= static_cast<double>(motion.length));
    }
    return hits;
}
