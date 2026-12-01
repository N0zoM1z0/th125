#pragma once
#include "StageTimer.hpp"
#include <stddef.h>

// Physical state rooted at 0x4B3058; the unaligned clock is target-attested.
#pragma pack(push, 4)
struct GameStateView
{
    unsigned char unknown000[0x34];
    int playerCharacter;
    unsigned char unknown038[0x4c - 0x38];
    unsigned int unknown04c;
    unsigned char unknown050[4];
    int currentSceneIndex;
    unsigned char unknown058[0x68 - 0x58];
    unsigned int sceneFrames, totalFrames;
    unsigned char unknown070[0x80 - 0x70];
    unsigned int unknown080;
    unsigned char unknown084[8];
    double sceneStartTime;
    unsigned char unknown094[0xa8 - 0x94];
    StageTimerView time;
    unsigned int flags;
};
#pragma pack(pop)

extern GameStateView g_GameState;
void __stdcall RefreshSceneState(GameStateView *state);
typedef char GameStateCharacterOffset[(offsetof(GameStateView, playerCharacter) == 0x34) ? 1 : -1];
typedef char GameStateSceneOffset[(offsetof(GameStateView, currentSceneIndex) == 0x54) ? 1 : -1];
typedef char GameStateFramesOffset[(offsetof(GameStateView, sceneFrames) == 0x68) ? 1 : -1];
typedef char GameStateClockOffset[(offsetof(GameStateView, sceneStartTime) == 0x8c) ? 1 : -1];
typedef char GameStateTimerOffset[(offsetof(GameStateView, time) == 0xa8) ? 1 : -1];
typedef char GameStateSize[(sizeof(GameStateView) == 0xc0) ? 1 : -1];
