#include "BestShotData.hpp"
#include "GameState.hpp"
#include "AnimationDocument.hpp"
#include <stdlib.h>
#include <string.h>

int __stdcall CaptureBestShotPixels(int index, PhotoCameraView *camera)
{
    int slot = g_GameState.playerCharacter * 140 + g_GameState.currentSceneIndex;
    ScoreDataView *data = g_ScoreData;
    IDirect3DSurface9 *surface = 0;
    unsigned char *allocated = static_cast<unsigned char *>(
        malloc(data->bestShots[slot].header.height * data->bestShots[slot].header.width * data->bestShots[slot].header.bytesPerPixel));
    data->bestShots[g_GameState.playerCharacter * 140 + g_GameState.currentSceneIndex].pixels = allocated;
    IDirect3DTexture9 *texture = camera->document->textures[index].texture;
    texture->GetSurfaceLevel(0, &surface);
    D3DLOCKED_RECT locked;
    surface->LockRect(&locked, 0, 0);
    data = g_ScoreData;
    unsigned char *destination = data->bestShots[g_GameState.playerCharacter * 140 + g_GameState.currentSceneIndex].pixels;
    unsigned char *source = static_cast<unsigned char *>(locked.pBits);
    for (int row = 0; row < data->bestShots[g_GameState.playerCharacter * 140 + g_GameState.currentSceneIndex].header.height; ++row)
    {
        memcpy(destination, source, data->bestShots[g_GameState.playerCharacter * 140 + g_GameState.currentSceneIndex].header.width * data->bestShots[g_GameState.playerCharacter * 140 + g_GameState.currentSceneIndex].header.bytesPerPixel);
        source += locked.Pitch;
        destination += data->bestShots[g_GameState.playerCharacter * 140 + g_GameState.currentSceneIndex].header.width * data->bestShots[g_GameState.playerCharacter * 140 + g_GameState.currentSceneIndex].header.bytesPerPixel;
    }
    surface->UnlockRect();
    surface->Release();
    return 0;
}
