#include "PlayerCameraShotResult.hpp"
#include "AnimationDocument.hpp"
#include "AngleMath.hpp"
#include "BulletCancel.hpp"
#include "GameState.hpp"
#include <math.h>
#include <string.h>

int __stdcall PlayerCameraFrameContainsCircle(float x, float y, float width, float height,
    float angle, float pointX, float pointY, float radius);
float __stdcall PlayerCameraShotAngleDifference(float angle, float reference);

extern int *g_PlayerCameraSceneKind;
struct PlayerCameraLaserScoreView { unsigned char unknown000[0x48c]; int points; };
extern PlayerCameraLaserScoreView *g_PlayerCameraLaserScore;

namespace
{
struct CameraShotEnemyScoreView { unsigned char unknown000[0x20]; int points; };
struct CameraShotHudScoreView { unsigned char unknown000[0xa3e0]; float multiplier; };
struct CameraShotMetadataView { unsigned char unknown000[0x110]; int points; };
struct CameraShotBlockedView { unsigned char unknown000[0x13bc]; int blocked; };
// Bit 0 of the camera flags records whether the frame holds a target.
struct CameraShotFlagBits { unsigned int hasTarget : 1; };
// Bit 3 of the summary flags marks a target with a health gauge.
struct ShotSummaryFlagBits { unsigned int bits0 : 3, damagedTarget : 1; };

static __forceinline float RoundShotMultiplier(float value)
{
    float scaled = static_cast<float>(value * 100.0);
    float whole = static_cast<float>(floor(static_cast<double>(scaled)));
    return static_cast<float>(whole / 100.0);
}
}

int PlayerCameraUpdateView::SummarizeShot(BulletTransformView *bullets,
    PlayerCameraShotSummary *summary, int enemies, int lasers)
{
    PlayerCameraUpdateView *camera = this;
    struct { float distance, health; int points; } locals;
    int nearby = summary->nearbyPoints;
    memset(summary, 0, sizeof(*summary));
    summary->flags |= 0x300000;
    locals.points = 0;
    summary->capturedCount = 0;
    summary->nearbyPoints = nearby;
    CameraVector targetPosition, targetSize;
    BulletTransformView *firstBullet = bullets;
    int targets = PlayerCameraHasTarget(camera, &locals.distance, &locals.health, &targetPosition, &targetSize);
    reinterpret_cast<CameraShotFlagBits *>(&camera->flags)->hasTarget = targets != 0;
    int clear = reinterpret_cast<CameraShotBlockedView *>(camera)->blocked == 0;
    while (bullets)
    {
        CameraShotMetadataView *metadata = reinterpret_cast<CameraShotMetadataView *>(bullets->spriteMetadata);
        ++summary->capturedCount;
        BulletTransformView *next = bullets->nextCaptured;
        int value = metadata->points;
        if ((camera->flags & 1) && clear)
        {
            float radius = static_cast<float>(bullets->sprite->width / 3.0);
            if (CheckRotatedCaptureCircle(targetPosition.x, targetPosition.y,
                static_cast<float>(targetSize.x * 0.75), static_cast<float>(targetSize.y * 0.75),
                0.0f, bullets->position.x, bullets->position.y, radius)) clear = 0;
        }
        if (bullets->lifetime.current < 8) value /= 2;
        else if (bullets->lifetime.current < 16)
            value = static_cast<int>(value / ((16.0 - bullets->lifetime.fraction) * 0.125 + 1.0));
        if (bullets->speed >= 6.0f) value *= 4;
        else if (bullets->speed >= 2.0f)
            value += static_cast<int>((static_cast<double>(bullets->speed) - 2.0) * value);
        locals.points += value;
        BeginBulletCaptureRestore(bullets);
        bullets = next;
    }
    summary->capturedCount += enemies + lasers;
    locals.points += enemies * 170 + g_PlayerCameraLaserScore->points +
        reinterpret_cast<CameraShotEnemyScoreView *>(g_PlayerCameraEnemies)->points;
    locals.points = static_cast<int>(static_cast<double>(locals.points) *
        reinterpret_cast<CameraShotHudScoreView *>(g_PlayerCameraHud)->multiplier);
    summary->basePoints = locals.points;
    int hit = camera->flags & 1;
    summary->flags = (summary->flags & ~1u) | hit;

    double multiplier;
    if (locals.distance >= 96.0f) multiplier = static_cast<double>(1.2f);
    else if (locals.distance <= 8.0f) multiplier = 2.0;
    else multiplier = 2.0 -
        ((static_cast<double>(locals.distance) - 8.0) / 88.0) * static_cast<double>(0.8f);
    float distanceMultiplier = RoundShotMultiplier(static_cast<float>(multiplier));
    summary->distanceMultiplier = distanceMultiplier;
    reinterpret_cast<ShotSummaryFlagBits *>(&summary->flags)->damagedTarget = locals.health > 0.0f;
    if (locals.health >= 0.8f) multiplier = 1.5;
    else multiplier = (static_cast<double>(locals.health) * static_cast<double>(0.3f)) /
        static_cast<double>(0.8f) + static_cast<double>(1.2f);
    float healthMultiplier = RoundShotMultiplier(static_cast<float>(multiplier));
    summary->healthMultiplier = healthMultiplier;

    if (PlayerCameraFrameContainsCircle(camera->center.x, camera->center.y,
        camera->extent.x, camera->extent.y, camera->angle,
        g_PlayerSystem->position.x, g_PlayerSystem->position.y, 12.0f))
    {
        if (summary->flags & 1) summary->flags |= 4;
        else summary->flags |= 2;
    }
    if ((summary->flags & 1) && (*g_PlayerCameraSceneKind == 0x46 || *g_PlayerCameraSceneKind == 0x4c))
    {
        summary->flags |= 0x10000000;
        locals.points += 666;
    }
    if (clear && (summary->flags & 1))
    {
        summary->flags |= 0x8000000;
        summary->clearBonus = 600;
        locals.points += 600;
    }
    if ((summary->flags & 1) && (summary->flags & 2)) goto flagsDone;
    if (summary->flags & 1)
    {
        if (!summary->capturedCount)
        {
            summary->flags |= 0x10000;
            locals.points += 100;
        }
    }
    else if (summary->flags & 2)
    {
        if (!summary->capturedCount)
        {
            summary->flags |= 0x10000;
            locals.points += 100;
        }
    }
    else if (!summary->capturedCount) summary->flags |= 0x8000;
flagsDone:

    // The query only supplies targetPosition on a hit. The original still
    // evaluates this direction on a miss; its discarded result can affect errno.
    float targetAngle = NormalizeAngle(PlayerCameraAngleTowardPlayer(&targetPosition));
    float frameAngle = NormalizeAngle(PlayerCameraAngleTowardPlayer(&camera->center));
    const double pi = static_cast<double>(3.1415927410125732f);
    const double halfPi = static_cast<double>(1.5707963705062866f);
    const double quarterPi = static_cast<double>(0.7853981852531433f);
    if (hit)
    {
        if (!g_GameState.playerCharacter)
        {
            float reference = NormalizeAngle(static_cast<float>(targetAngle - halfPi));
            float difference = fabsf(NormalizeAngle(PlayerCameraShotAngleDifference(camera->angle, reference)));
            if (difference >= halfPi) difference = static_cast<float>(pi - difference);
            summary->angleMultiplier = static_cast<float>(
                (difference * static_cast<double>(0.32f)) / halfPi + static_cast<double>(0.98f));
            if (summary->angleMultiplier >= 1.3f) summary->angleMultiplier = 1.3f;
            else if (summary->angleMultiplier <= 1.0f) summary->angleMultiplier = 1.0f;
        }
        else
        {
            float difference = fabsf(NormalizeAngle(PlayerCameraShotAngleDifference(camera->angle, targetAngle)));
            if (difference >= halfPi) difference = static_cast<float>(pi - difference);
            summary->angleMultiplier = static_cast<float>(
                (difference * static_cast<double>(0.72f)) / halfPi + static_cast<double>(0.98f));
            if (summary->angleMultiplier >= static_cast<double>(1.7f)) summary->angleMultiplier = 1.7f;
            else if (summary->angleMultiplier <= 1.0f) summary->angleMultiplier = 1.0f;
        }
        summary->angleMultiplier = RoundShotMultiplier(summary->angleMultiplier);
        summary->flags |= 0x800000;

        double dx = static_cast<double>(targetPosition.x) - g_PlayerSystem->position.x;
        double dy = static_cast<double>(targetPosition.y) - g_PlayerSystem->position.y;
        float distanceSquared = static_cast<float>(dx * dx + dy * dy);
        float alignment = fabsf(NormalizeAngle(PlayerCameraShotAngleDifference(targetAngle, frameAngle)));
        if (alignment < quarterPi && distanceSquared < 3600.0)
        {
            float length = static_cast<float>(sqrt(static_cast<double>(distanceSquared)));
            summary->flags |= 0x400000;
            summary->closeBonus = static_cast<int>(((90.0 - length) * 900.0) / 60.0 + 100.0);
            if (summary->closeBonus >= 1000) summary->closeBonus = 1000;
            locals.points += summary->closeBonus;
        }
    }
    if (hit)
    {
        summary->directionBonus = 0;
        if (fabsf(targetAngle) < quarterPi ||
            fabsf(NormalizeAngle(static_cast<float>(targetAngle + pi))) < quarterPi)
        {
            summary->flags |= 0x4000000;
            summary->directionBonus = 200;
            locals.points += summary->directionBonus;
        }
        else if (fabsf(NormalizeAngle(PlayerCameraAngleDifference(targetAngle, static_cast<float>(halfPi)))) < halfPi)
        {
            summary->flags |= 0x1000000;
            summary->directionBonus = 100;
            locals.points += summary->directionBonus;
        }
        else
        {
            summary->flags |= 0x2000000;
            summary->directionBonus = 300;
            locals.points += summary->directionBonus;
        }
    }
    if (nearby >= 2)
    {
        int bonus = nearby >= 25 ? 2000 : nearby * 80;
        summary->flags |= 0x10;
        locals.points += bonus;
        summary->nearbyBonus = bonus;
    }

    int colors[7];
    colors[0] = 0;
    colors[1] = 0;
    colors[2] = 0;
    colors[3] = 0;
    colors[4] = 0;
    colors[5] = 0;
    colors[6] = 0;
    for (BulletTransformView *bullet = firstBullet; bullet; bullet = bullet->nextCaptured)
    {
        if (bullet->type > 17) continue;
        short color = bullet->color;
        if (color == 1 || color == 2) ++colors[0];
        else if (color == 3 || color == 4) ++colors[1];
        else if (color == 5 || color == 6) ++colors[2];
        else if (color == 7 || color == 8) ++colors[3];
        else if (color == 9 || color == 10 || color == 11) ++colors[4];
        else if (color == 12 || color == 13) ++colors[5];
        else if (color == 14) ++colors[6];
    }
    if (colors[0] >= 100)
    {
        summary->flags |= 0x40;
        locals.points += 300;
    }
    if (colors[1] >= 100)
    {
        summary->flags |= 0x80;
        locals.points += 300;
    }
    if (colors[2] >= 100)
    {
        summary->flags |= 0x100;
        locals.points += 300;
    }
    if (colors[3] >= 100)
    {
        summary->flags |= 0x200;
        locals.points += 300;
    }
    if (colors[4] >= 100)
    {
        summary->flags |= 0x400;
        locals.points += 300;
    }
    if (colors[5] >= 100)
    {
        summary->flags |= 0x800;
        locals.points += 300;
    }
    if (colors[6] >= 100)
    {
        summary->flags |= 0x1000;
        locals.points += 300;
    }
    int groups = 0;
    for (int i = 0; i < 7; ++i)
        if (colors[i] >= 20) ++groups;
    if (groups >= 3)
    {
        summary->flags |= 0x2000;
        locals.points += 900;
    }
    groups = 0;
    for (int i = 0; i < 7; ++i)
        if (colors[i] >= 1) ++groups;
    if (groups >= 7)
    {
        summary->flags |= 0x4000;
        locals.points += 2100;
    }
    if (summary->flags & 4)
        locals.points = static_cast<int>(locals.points * distanceMultiplier * 1.5);
    else if (summary->flags & 1)
        locals.points = static_cast<int>(locals.points * distanceMultiplier);
    else if (summary->flags & 2)
        locals.points = static_cast<int>(locals.points * static_cast<double>(1.2f));
    if (summary->flags & 8)
        locals.points = static_cast<int>(locals.points * healthMultiplier);
    if (summary->flags & 0x800000)
        locals.points = static_cast<int>(summary->angleMultiplier * locals.points);
    summary->score = locals.points;
    return 0;
}
