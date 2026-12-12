#pragma once
#include "StageSceneOverlay.hpp"

int __stdcall InitializeStageSceneStorage(StageScriptView *self, const char *filename);
int __fastcall StageSceneTickCallback(void *context);
int __fastcall StageSceneDrawCallback(void *context);
int __fastcall StageSceneOverlayCallback(void *context);
