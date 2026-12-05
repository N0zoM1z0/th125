#pragma once
#include "RuntimeCamera.hpp"

// Preset vectors are built through a constructor, as in TH11's exact twins;
// each assignment copies a stack temporary into the camera.
struct RuntimeCameraPreset : CameraVector
{
    RuntimeCameraPreset(float px, float py, float pz) { x = px; y = py; z = pz; }
};

void __cdecl SetRuntimeCameraDefaults();
