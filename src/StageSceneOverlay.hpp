#pragma once
#include "StageScript.hpp"
#include "RuntimeCamera.hpp"
#include "MainRuntime.hpp"

// The stage camera includes the copied 0x118-byte runtime camera record.
struct StageOverlayCameraView
{
    RuntimeCameraView view;
    CameraVector updateOffset;
    float fogStart, fogEnd;
    unsigned char unknown104[0x10];
    unsigned int fogColor;
};
typedef char StageOverlayCameraSize[(sizeof(StageOverlayCameraView) == 0x118) ? 1 : -1];
typedef char StageOverlayFogOffset[(offsetof(StageOverlayCameraView, fogColor) == 0x114) ? 1 : -1];

int __stdcall DrawStageSceneOverlay(StageScriptView *self);
int __stdcall DrawStageSceneLayer(StageScriptView *self, int layer);
