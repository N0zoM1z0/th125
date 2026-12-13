#include "PhotoEnemyState.hpp"
#include "BulletReward.hpp"
#include "AngleMath.hpp"
#include "Random.hpp"

namespace EnemyPhoto
{
struct ShotRewardPosition : BulletVectorView
{
    void SetEllipsePosition(float angle, float radiusX, float radiusY);
};

void ShotRewardBurst::Scatter(const CameraVector &position)
{
    const double pi = static_cast<double>(3.1415927f);
    const double quarterTurn = static_cast<double>(1.5707964f);
    const float initial = static_cast<float>(NextRandom32(&g_TextRandomState) / 2147483648.0 - 1.0);
    float angle = static_cast<float>(initial * pi);
    for (int item = 0; item < count; ++item)
    {
        ShotRewardPosition drop;
        drop.SetEllipsePosition(angle, radiusX, radiusY);
        const float unitRadius = static_cast<float>(NextRandom32(&g_TextRandomState) / 4294967296.0);
        const float radius = static_cast<float>(0.5 + unitRadius * 0.5);
        drop.x *= radius;
        drop.y *= radius;
        drop.x = position.x + drop.x;
        drop.y = position.y + drop.y;
        drop.z = static_cast<float>(position.z + 0.0);
        SpawnBulletReward(&drop, -1);
        const float noise = static_cast<float>(NextRandom32(&g_TextRandomState) / 2147483648.0 - 1.0);
        const float jitter = static_cast<float>(noise * pi);
        angle = NormalizeAngle(static_cast<float>((angle + quarterTurn) + jitter * 0.25));
    }
    count = 0;
    pending = 0;
}
}
