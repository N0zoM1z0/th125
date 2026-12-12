#include "PlayerPhotoEffects.hpp"
#include "BestShotData.hpp"
#include "AnimationDocument.hpp"
#include "CameraVector.hpp"
#include <string.h>

namespace
{
struct PhotoRasterView
{
    unsigned char unknown000[0x9fc];
    RECT crop;
    unsigned char unknowna0c[0xa84 - 0xa0c];
    int slot;
    unsigned char unknowna88[0xa3e4 - 0xa88];
    AnimationDocumentView *document;
};
typedef char PhotoRasterLayout[(offsetof(PhotoRasterView, crop) == 0x9fc &&
    offsetof(PhotoRasterView, document) == 0xa3e4) ? 1 : -1];
}

// Paint from the clip rectangle to the first edge, and from the second edge
// to the far side. The middle point is shared by both directed edges.
void __stdcall FillPhotoTriangle(PhotoCameraView *camera, const CameraVector *a,
    const CameraVector *b, const CameraVector *c, int value, D3DLOCKED_RECT *locked)
{
    PhotoRasterView *photo = reinterpret_cast<PhotoRasterView *>(camera);
    const double half = 0.5;
    const double firstDx = static_cast<double>(b->x) - a->x;
    if (half < firstDx)
    {
        const float slope = (b->y - a->y) / firstDx;
        const float intercept = (b->x * a->y - a->x * b->y) / firstDx;
        for (int y = photo->crop.top; y < photo->crop.bottom; ++y)
        {
            unsigned char *scan = static_cast<unsigned char *>(locked->pBits) + locked->Pitch * y;
            int edge = static_cast<int>((y - intercept) / slope + half);
            if (edge > photo->crop.right)
                edge = photo->crop.right;
            if (edge > photo->crop.left)
            {
                unsigned int pixelBytes = photo->document->textures[photo->slot].bytesPerPixel;
                memset(scan + pixelBytes * photo->crop.left, value, pixelBytes * (edge - photo->crop.left));
            }
        }
    }
    const double secondDx = static_cast<double>(c->x) - b->x;
    if (secondDx > half)
    {
        const float slope = (c->y - b->y) / secondDx;
        const float intercept = (c->x * b->y - b->x * c->y) / secondDx;
        for (int y = photo->crop.top; y < photo->crop.bottom; ++y)
        {
            int edge = static_cast<int>((y - intercept) / slope + half);
            if (edge < 0)
                edge = 0;
            if ((value == 0 && edge >= 0) || photo->crop.left <= edge)
            {
                int right = photo->crop.right;
                if (edge < right)
                {
                    unsigned int pixelBytes = photo->document->textures[photo->slot].bytesPerPixel;
                    unsigned char *scan = static_cast<unsigned char *>(locked->pBits) + locked->Pitch * y;
                    memset(scan + pixelBytes * edge, value, pixelBytes * (right - edge));
                }
            }
        }
    }
}
