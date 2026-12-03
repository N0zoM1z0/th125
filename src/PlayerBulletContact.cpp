#include "BulletUpdate.hpp"
#include "PlayerResources.hpp"
#include "SceneLifecycle.hpp"

void __stdcall BeginPlayerHit(PlayerSystemView *player);

namespace
{
// The live rectangular hit box is separate from the three configured extents.
struct PlayerHitBounds
{
    CameraVector minimum, maximum;
};

static __forceinline const PlayerHitBounds &HitBounds(const PlayerSystemView *player)
{
    return *reinterpret_cast<const PlayerHitBounds *>(player->unknown4d4 + (0x5a4 - 0x4d4));
}

struct BulletContactEdges
{
    float right, bottom, left, top;
};

static __forceinline bool MissesPlayerBox(const PlayerHitBounds &bounds, const BulletContactEdges &edges)
{
    return bounds.minimum.x > edges.right || bounds.minimum.y > edges.bottom ||
        bounds.maximum.x < edges.left || bounds.maximum.y < edges.top;
}

static __forceinline bool PlayerHitSuppressed(const PlayerSystemView *player)
{
    return (g_SceneRefresh && g_SceneRefresh->suppressed) ||
        player->state == 2 || player->state == 3;
}
}

int __stdcall CheckBulletRectangle(const BulletVectorView *position, const BulletCollisionSize *size)
{
    PlayerSystemView *player = g_PlayerSystem;
    const PlayerHitBounds &bounds = HitBounds(player);
    const double halfWidth = size->width * 0.5;
    BulletContactEdges edges;
    edges.left = static_cast<float>(position->x - halfWidth);
    const double halfHeight = 0.5 * size->height;
    edges.top = static_cast<float>(position->y - halfHeight);
    edges.right = static_cast<float>(position->x + halfWidth);
    edges.bottom = static_cast<float>(halfHeight + position->y);
    if (!MissesPlayerBox(bounds, edges))
    {
        if (PlayerHitSuppressed(player)) return 0;
        BeginPlayerHit(player);
        return 1;
    }
    edges.left = static_cast<float>(position->x - 24.0);
    edges.top = static_cast<float>(position->y - 24.0);
    edges.right = static_cast<float>(position->x + 24.0);
    edges.bottom = static_cast<float>(24.0 + position->y);
    if (!MissesPlayerBox(bounds, edges)) return 2;
    return 0;
}

int __stdcall CheckBulletCircle(const BulletVectorView *position, float radius)
{
    PlayerSystemView *player = g_PlayerSystem;
    const double dy = static_cast<double>(player->position.y) - position->y;
    const double dx = static_cast<double>(player->position.x) - position->x;
    const float distanceSquared = static_cast<float>(dx * dx + dy * dy);
    const double playerRadius =
        reinterpret_cast<const PlayerDataHeaderView *>(player->playerData)->extent0;
    const double radiusSquared = static_cast<double>(radius) * radius;
    if (distanceSquared >= playerRadius * playerRadius + radiusSquared)
    {
        radius = static_cast<float>(radius / 2.5);
        if (radius < 40.0f) radius = 40.0f;
        // Reload the current player settings for the graze check.
        const double grazeRadius = radius + static_cast<double>(
            reinterpret_cast<const PlayerDataHeaderView *>(g_PlayerSystem->playerData)->extent0);
        if (grazeRadius * grazeRadius + radiusSquared <= distanceSquared) return 0;
        return 2;
    }
    if (PlayerHitSuppressed(player)) return 0;
    BeginPlayerHit(player);
    return 1;
}
