#include "LineLaserBounce.hpp"
#include "AngleMath.hpp"
#include "BulletSoundQueue.hpp"
#include "CameraVector.hpp"

void __stdcall WriteLaserRibbonPolar(CameraVector *position, float angle, float magnitude);
int __stdcall IntersectPhotoSegments(float ax, float ay, float bx, float by,
    float cx, float cy, float dx, float dy, float *x, float *y);
int __stdcall CreateLaser(int kind, void *config);

struct LineLaserReflectionConfigView
{
    CameraVector origin;
    float angle;
    unsigned char unknown010[0x10];
    float speed;
    unsigned char unknown024[4];
    float startFrame;
    unsigned char unknown02c[0x1e4 - 0x2c];
    int reflectionSound;
};
struct LineLaserBounceView
{
    unsigned char unknown000[0x50];
    CameraVector origin;
    unsigned char unknown05c[12];
    float angle, length;
    unsigned char unknown070[0x168 - 0x70];
    float reflectionSpeed;
    unsigned char unknown16c[0x184 - 0x16c];
    unsigned int reflectionFlags;
    unsigned char unknown188[0x430 - 0x188];
    unsigned int activeActions;
    unsigned char unknown434[0x454 - 0x434];
    LineLaserReflectionConfigView config;
};
typedef char LineLaserBounceFlagsOffset[(offsetof(LineLaserBounceView, reflectionFlags) == 0x184) ? 1 : -1];
typedef char LineLaserBounceActionOffset[(offsetof(LineLaserBounceView, activeActions) == 0x430) ? 1 : -1];
typedef char LineLaserBounceConfigOffset[(offsetof(LineLaserBounceView, config) == 0x454) ? 1 : -1];
typedef char LineLaserReflectionConfigSize[(sizeof(LineLaserReflectionConfigView) == 0x1e8) ? 1 : -1];
typedef char LineLaserBounceSoundOffset[(offsetof(LineLaserReflectionConfigView, reflectionSound) == 0x1e4) ? 1 : -1];

namespace
{
static __forceinline void SpawnReflection(LineLaserBounceView *laser, const CameraVector &tip,
    float ax, float ay, float bx, float by, bool verticalEdge)
{
    LineLaserReflectionConfigView &config = laser->config;
    IntersectPhotoSegments(ax, ay, bx, by, tip.x, tip.y, laser->origin.x, laser->origin.y,
        &config.origin.x, &config.origin.y);
    config.origin.z = 0.0f;
    if (verticalEdge)
        config.angle = NormalizeAngle(static_cast<float>(-laser->angle -
            static_cast<double>(3.14159265358979323846f)));
    else
        config.angle = -laser->angle;
    config.speed = laser->reflectionSpeed;
    config.startFrame = 0.0f;
    CreateLaser(0, &config);
}
}

int __fastcall ReflectLineLaser(LineLaserBounceView *laser)
{
    CameraVector tip;
    WriteLaserRibbonPolar(&tip, laser->angle, laser->length);
    tip.x = laser->origin.x + tip.x;
    tip.y = laser->origin.y + tip.y;
    tip.z = 0.0f;

    const float margin = 0.0f;
    if (!(tip.x + margin <= -192.0 || tip.x - margin >= 192.0 ||
          tip.y + margin <= 0.0 || tip.y - margin >= 448.0))
        return 0;

    bool reflected = false;
    if ((laser->reflectionFlags & 1) && tip.y < 0.0)
    {
        if (!(laser->reflectionFlags & 0x10))
            SpawnReflection(laser, tip, -256.0f, 0.0f, 256.0f, 0.0f, false);
        reflected = true;
    }
    if ((laser->reflectionFlags & 2) && tip.y > 448.0)
    {
        if (!(laser->reflectionFlags & 0x10))
            SpawnReflection(laser, tip, -256.0f, 448.0f, 256.0f, 448.0f, false);
        reflected = true;
    }
    if ((laser->reflectionFlags & 4) && tip.x < -192.0f)
    {
        if (!(laser->reflectionFlags & 0x10))
            SpawnReflection(laser, tip, -192.0f, -192.0f, -192.0f, 640.0f, true);
        reflected = true;
    }
    if ((laser->reflectionFlags & 8) && tip.x > 192.0f)
    {
        if (!(laser->reflectionFlags & 0x10))
            SpawnReflection(laser, tip, 192.0f, -192.0f, 192.0f, 640.0f, true);
        reflected = true;
    }
    if (!reflected) return 0;

    int sound = laser->config.reflectionSound;
    laser->activeActions &= ~0x100u;
    if (sound >= 0) g_BulletSoundPlayer.Play(sound);
    return 1;
}
