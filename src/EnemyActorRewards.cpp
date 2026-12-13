#include "PhotoEnemyState.hpp"
#include "BulletReward.hpp"
#include "AngleMath.hpp"
#include "Random.hpp"
#include <string.h>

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
    const float initial = static_cast<float>(static_cast<float>(NextRandom32(&g_TextRandomState)) / 2147483648.0 - 1.0);
    float angle = static_cast<float>(initial * pi);
    for (int item = 0; item < count; ++item)
    {
        ShotRewardPosition drop;
        drop.SetEllipsePosition(angle, radiusX, radiusY);
        const float unitRadius = static_cast<float>(static_cast<float>(NextRandom32(&g_TextRandomState)) / 4294967296.0);
        const float radius = static_cast<float>(0.5 + unitRadius * 0.5);
        drop.x *= radius;
        drop.y *= radius;
        const float x = position.x;
        const float y = position.y;
        drop.x += x;
        drop.y += y;
        drop.z = static_cast<float>(position.z + 0.0);
        SpawnBulletReward(&drop, -1);
        const float noise = static_cast<float>(static_cast<float>(NextRandom32(&g_TextRandomState)) / 2147483648.0 - 1.0);
        const float jitter = static_cast<float>(noise * pi);
        const double turn = jitter * 0.25;
        angle = NormalizeAngle(static_cast<float>(turn + (angle + quarterTurn)));
    }
    memset(&count, 0, sizeof(count) + sizeof(pending));
}
}
