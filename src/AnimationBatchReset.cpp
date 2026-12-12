#include "AnimationBatchRendering.hpp"

namespace
{
struct AnimationBatchStorageView
{
    unsigned char unknown000[0x4bd6a8];
    unsigned int pendingQuads;
    unsigned char vertices[0x380000];
    void *batchBase, *batchBegin;
    unsigned int pendingSecondary;
    unsigned char secondaryVertices[0x50000];
    void *secondaryCursor, *secondaryBase;
};
typedef char BatchResetCursorOffset[(offsetof(AnimationBatchStorageView, secondaryCursor) == 0x88d6b8) ? 1 : -1];
}

void ResetAnimationBatchBuffers()
{
    AnimationBatchStorageView *batch =
        reinterpret_cast<AnimationBatchStorageView *>(g_AnimationManager);
    batch->batchBase = batch->vertices;
    batch->batchBegin = batch->vertices;
    batch->pendingQuads = 0;
    batch->pendingSecondary = 0;
    batch->secondaryCursor = batch->secondaryVertices;
    batch->secondaryBase = batch->secondaryVertices;
}
