#pragma once

struct PlayerCameraLaserScoreView;

int __stdcall UpdateLaserManager(PlayerCameraLaserScoreView *manager);
int __stdcall DrawLaserManager(PlayerCameraLaserScoreView *manager);
int __fastcall LaserManagerTickCallback(void *context);
int __fastcall LaserManagerDrawCallback(void *context);
