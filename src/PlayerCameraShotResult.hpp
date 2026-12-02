#pragma once
#include "PlayerCameraUpdate.hpp"
#include "BulletTransform.hpp"

// Result payload passed between shot scoring and HUD photo creation.
struct PlayerCameraShotSummary
{
    unsigned int flags;
    int score;
    unsigned int unknown008, capturedCount;
    int nearbyPoints;
    unsigned int unknown014[19];
};
typedef char PlayerCameraShotSummarySize[(sizeof(PlayerCameraShotSummary)==0x60)?1:-1];

int __stdcall CountNearbyPlayerCameraLaserPoints(const CameraVector *position, float radius);
int __stdcall CapturePlayerCameraLasers(const CameraVector *center, const CameraVector *extent,
    float angle, int *blocked);
int __stdcall CapturePlayerCameraEnemies(const CameraVector *center, const CameraVector *extent,
    float angle, int *blocked);
float __stdcall PlayerCameraAngleDifference(float angle, float reference);
void __stdcall SummarizePlayerCameraShot(PlayerCameraUpdateView *camera,
    BulletTransformView *bullets, int enemies, int lasers, PlayerCameraShotSummary *summary);
int __stdcall SubmitPlayerCameraPhoto(const CameraVector *center, int slot,
    int width, int height, float angle, int score, const PlayerCameraShotSummary *summary,
    int successful);
