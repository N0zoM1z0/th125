#pragma once
#include "RuntimeCamera.hpp"

float __stdcall CameraTangent(float angle);
// Screen-aligned perspective used for 2D layers: the eye looks straight down
// the Z axis at the viewport centre with a fixed narrow field of view.
void __stdcall ApplyFlatCamera(RuntimeCameraView *camera);
