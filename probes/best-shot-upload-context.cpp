#include "BestShotData.hpp"

extern "C" int __stdcall BestShotUploadProbe(AnimationDocumentView *document, int character, int scene)
{
    return UploadBestShotPixels(document, character, scene);
}
