#pragma once
#include "PlayerLifecycle.hpp"
#include "AnimationDocumentLifetime.hpp"
#include "GameState.hpp"

struct PlayerShotRecordView
{
    short kind;
    unsigned char unknown002[0x36];
};

struct PlayerShotSlotView
{
    union { unsigned int offset; PlayerShotRecordView *records; };
    unsigned int unknown004;
};

struct PlayerDataHeaderView
{
    unsigned short unknown000, count;
    float extent0, extent1, unknown00c, extent2;
    float axisX, axisY, diagonalX, diagonalY;
};

int __stdcall LoadPlayerData(PlayerSystemView *player);
void __stdcall ResetPlayerState(PlayerSystemView *player);
void DestroyPlayerSystem();

extern const char g_PlayerAnimationFile[], g_Player2AnimationFile[];
extern const char g_PlayerDataFile[], g_PlayerDataError[];
int __fastcall PlayerTick(void *context);
int __fastcall PlayerDraw(void *context);
int __fastcall PlayerExtraDraw(void *context);

typedef char PlayerDataHeaderSize[(sizeof(PlayerDataHeaderView) == 0x24) ? 1 : -1];
typedef char PlayerShotRecordSize[(sizeof(PlayerShotRecordView) == 0x38) ? 1 : -1];
typedef char PlayerShotSlotSize[(sizeof(PlayerShotSlotView) == 8) ? 1 : -1];
