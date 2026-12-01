// Compile-only dynamic calls to the two observed TH125 pixel-processing callers.
#include "AnimationTextureUpload.hpp"

extern "C" int __stdcall AnimationTextureUploadProbe(AnimationDocumentTextureView *texture,
    const unsigned char *data, unsigned int size, unsigned int format, int region)
{
    int result = UploadAnimationTextureImage(texture, data, size, format);
    if (region)
        result += UploadAnimationTextureImageRegion(texture, data, size);
    return result;
}
