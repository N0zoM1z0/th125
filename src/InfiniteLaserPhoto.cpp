#include "InfiniteLaserPhoto.hpp"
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

__forceinline AnimationVmView *FindPhotoVm(unsigned int id)
{
    if (!id) return 0;
    for (AnimationVmLinkView *link = g_AnimationManager->active; link; link = link->next)
        if (link->vm->id == static_cast<int>(id)) return link->vm;
    for (AnimationVmLinkView *link = g_AnimationManager->secondary; link; link = link->next)
        if (link->vm->id == static_cast<int>(id)) return link->vm;
    return 0;
}
__forceinline AnimationVmView *FindPhotoAnimation(AnimationVmId *id)
{
    AnimationVmView *vm = FindPhotoVm(id->value);
    if (!vm) id->value = 0;
    return vm;
}
struct PhotoPlanePoint
{
    float x, y, z;
    PhotoPlanePoint(float xValue, float yValue) : x(xValue), y(yValue) {}
    __forceinline void Rotate(float sine, float cosine)
    {
        // A local copy of the cosine decides the x87 operand order.
        float axisX = cosine;
        float rotated = axisX * x - y * sine;
        y = sine * x + y * axisX;
        x = rotated;
    }
    __forceinline void operator+=(const CameraVector &step)
    {
        x = step.x + x;
        y = step.y + y;
    }
};
}

// The first sample is the laser origin plus one step in the playfield plane.
static __forceinline CameraVector SumPhotoPosition(const CameraVector &origin,
    const float &x, const float &y)
{
    CameraVector result;
    result.x = origin.x + x;
    result.y = origin.y + y;
    result.z = static_cast<float>(origin.z + 0.0);
    return result;
}

// Count samples in the rotated photograph without retiring the beam.
// The independent target-overlap test contributes the blocking flag.
int InfiniteLaserPhotoView::ScorePhoto(const CameraVector *center,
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
    // The copy keeps the laser angle as the first operand of the sum.
    float spin = angle;
    localStep.FromAngleMagnitude(NormalizeAngle(motion.angle + spin), 8.0f);
    localStep.z = 0.0f;
    PhotoPlanePoint halfSize(static_cast<float>(extent->x * 0.5),
        static_cast<float>(extent->y * 0.5));
    rotated += localStep;

    LaserRibbonVectorView step;
    step.FromAngleMagnitude(motion.angle, 8.0f);
    step.z = 0.0f;
    CameraVector at;
    at = SumPhotoPosition(motion.origin, step.x, step.y);
    step += step;

    unsigned char selected[256];
    int mark = 0;
    if (16.0 <= static_cast<double>(motion.length))
    {
        float left = -halfSize.x;
        do
        {
            if (!*blocked)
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
                ++hits;
                selected[mark] = 1;
                int score = 18;
                if (motion.width >= 96.0f)
                    score = 22;
                else if (motion.width >= 16.0f && motion.width < 96.0f)
                    score = static_cast<int>((motion.width - 16.0) / 80.0 * 3.0 + 18.0 + 1.0);
                g_PlayerCameraLaserScore->photoPoints += score;
            }
            ++mark;
            at.x += step.x;
            at.y += step.y;
            // The shipped score traversal advances its photo-space sample
            // by eight units even though its world-space sample advances by sixteen.
            rotated += localStep;
            distance += 16.0;
        } while (distance + 8.0 <= static_cast<double>(motion.length));
    }
    return hits;
}
