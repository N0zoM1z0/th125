#pragma once
#include "PlayerCameraUpdate.hpp"
#include "BulletTransform.hpp"

// Result payload passed between shot scoring and HUD photo creation.
struct PlayerCameraShotSummary
{
    unsigned int flags;
    int score, basePoints, capturedCount, nearbyPoints, nearbyBonus;
    float distanceMultiplier, healthMultiplier, angleMultiplier;
    int closeBonus, directionBonus, clearBonus;
    unsigned int unknown030[12];
};
typedef char PlayerCameraShotSummarySize[(sizeof(PlayerCameraShotSummary)==0x60)?1:-1];

int __stdcall CountNearbyPlayerCameraLaserPoints(const CameraVector *position, float radius);
int __stdcall CapturePlayerCameraLasers(const CameraVector *center, const CameraVector *extent,
    float angle, int *blocked);
int __stdcall CapturePlayerCameraEnemies(const CameraVector *center, const CameraVector *extent,
    float angle, int *blocked);
float __stdcall PlayerCameraAngleDifference(float angle, float reference);
int __stdcall SummarizePlayerCameraShot(PlayerCameraUpdateView *camera,
    BulletTransformView *bullets, int enemies, int lasers, PlayerCameraShotSummary *summary);
int __stdcall SubmitPlayerCameraPhoto(const CameraVector *center, int slot,
    int width, int height, float angle, int score, const PlayerCameraShotSummary *summary,
    int successful);
