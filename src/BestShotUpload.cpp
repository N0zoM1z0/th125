#include "BestShotData.hpp"
#include "AnimationTexture.hpp"

int __stdcall UploadBestShotPixels(AnimationDocumentView *document, int character, int scene)
{
    ScoreDataView *data = g_ScoreData;
    IDirect3DSurface9 *surface = 0;
    IDirect3DTexture9 *texture = document->textures[1].texture;
    texture->GetSurfaceLevel(0, &surface);
    int slot = character * 140 + scene;
    if (data->bestShots[slot].pixelsValidated)
    {
        RECT rectangle;
        rectangle.left = 0;
        rectangle.top = 0;
        rectangle.right = data->bestShots[slot].header.width;
        rectangle.bottom = data->bestShots[slot].header.height;
        D3DXLoadSurfaceFromMemory(surface, 0, &rectangle, g_ScoreData->bestShots[slot].pixels,
            data->bestShots[slot].header.bytesPerPixel == 4 ? D3DFMT_A8R8G8B8 : D3DFMT_A4R4G4B4,
            data->bestShots[slot].header.width * data->bestShots[slot].header.bytesPerPixel, 0, &rectangle, 2, 0);
    }
    surface->Release();
    return 0;
}
