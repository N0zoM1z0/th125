#include "PlayerResources.hpp"
#include "ResourceFile.hpp"
#include <math.h>

int __stdcall LoadPlayerData(PlayerSystemView *player)
{
    if (player->playerData) return 0;
    player->playerData = LoadResourceFile(g_PlayerDataFile, 0, 0);
    if (!player->playerData) return -1;

    const float diagonalScale = static_cast<float>(cos(static_cast<double>(
        3.14159265358979323846f / 4.0f)));
    reinterpret_cast<PlayerDataHeaderView *>(player->playerData)->diagonalX =
        diagonalScale * reinterpret_cast<PlayerDataHeaderView *>(player->playerData)->axisX;
    reinterpret_cast<PlayerDataHeaderView *>(player->playerData)->diagonalY =
        diagonalScale * reinterpret_cast<PlayerDataHeaderView *>(player->playerData)->axisY;

    for (int i = 0; i < reinterpret_cast<PlayerDataHeaderView *>(player->playerData)->count; ++i)
    {
        PlayerShotSlotView *slots = reinterpret_cast<PlayerShotSlotView *>(
            player->playerData + sizeof(PlayerDataHeaderView));
        slots[i].offset += reinterpret_cast<unsigned int>(player->playerData);
        slots = reinterpret_cast<PlayerShotSlotView *>(
            player->playerData + sizeof(PlayerDataHeaderView));
        PlayerShotRecordView *record = slots[i].records;
        while (record->kind >= 0) ++record;
    }
    return 0;
}
