#pragma once

struct CameraVector;
struct PlayerCameraEnemyManagerView;

int __stdcall ClearEnemiesInPhoto(const CameraVector *center, const CameraVector *extent, float angle);
int __stdcall FinishEnemyPhotoCapture(PlayerCameraEnemyManagerView *manager);
int __fastcall TickPhotoEnemyManager(void *owner);
