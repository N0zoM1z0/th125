#pragma once
#include "AnimationRuntime.hpp"

struct SceneAssetsView;
struct BestShotRecordView;
struct CameraVector;

int __stdcall ConsumeSceneAssets(SceneAssetsView *view);
BestShotRecordView *__stdcall GetBestShotRecord(int character, int scene);

// Ordinary source declarations for native callees not reconstructed here.
void ClearPhotoDetailAnimations();
void __stdcall CreateSceneAnimation(SceneAssetsView *view, int script);
void __stdcall DrawPhotoDetails(const CameraVector *position, const void *metrics,
    int mode);
