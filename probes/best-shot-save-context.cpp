#include "BestShotData.hpp"
#include "ReplayCompression.hpp"

extern "C" unsigned char *__stdcall BestShotSaveProbe(unsigned char *input, int size,
    int *packedSize, int save, PhotoCameraView *camera, int index, AnimationDocumentView **observed,
    BestShotRecordView *record, int stride)
{
    if (save & 1) SaveBestShotData();
    if (save & 2)
    {
        CaptureBestShotPixels(index, camera);
        *observed = camera->document;
    }
    if (save & 4) FixBestShotEdges(input, &record->header, stride);
    return CompressReplayData(input, size, packedSize);
}
