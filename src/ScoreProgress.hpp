#pragma once
#include "BestShotData.hpp"

extern int g_SceneGroupCounts[14];
extern int g_SceneUnlockCaptureRequirements[14];
extern int g_SceneUnlockGroupCaptureRequirements[14];
extern int g_SceneAvailableCounts[14];

int __stdcall CountCapturedScenes(ScoreDataView *data, int character);
int __stdcall CountCapturedScenesInGroup(ScoreDataView *data, int group);
int __stdcall IsSceneGroupUnlocked(ScoreDataView *data, int group);
int FindHighestUnlockedSceneGroup();
int __stdcall CountSceneAttempts(ScoreDataView *data, int character);
int __stdcall CountSceneGroupAttempts(ScoreDataView *data, int character, int group);
int __stdcall CountAvailableScenes(int character);
