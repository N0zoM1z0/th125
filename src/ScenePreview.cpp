#include "ScenePreview.hpp"
#include "SceneAssets.hpp"
#include "SceneAssetRuntime.hpp"
#include "AnimationTextureUpload.hpp"
#include "BestShotData.hpp"
#include "CameraVector.hpp"
#include <stdlib.h>

static inline unsigned char *QueuedPointer(const SceneAssetQueueView &queue)
{
    return queue.count > 0 ? queue.values[0].pointer : 0;
}

int __stdcall ConsumeSceneAssets(SceneAssetsView *view)
{
    if (view->faceDataCount != 0)
    {
        if (view->faceDataCount == 1)
        {
            UploadAnimationTextureImage(&view->document->textures[3],
                view->faceData[0], view->faceSizes[0], 1);
            view->document->textures[3].texture->PreLoad();
        }
        if (view->faceData[0])
        {
            free(view->faceData[0]);
            view->faceData[0] = 0;
        }
        view->faceData[0] = 0;
        EnterSceneAssetQueueCritical();
        for (int i = 0; i < 2; ++i)
        {
            view->faceData[i] = view->faceData[i + 1];
            view->faceSizes[i] = view->faceSizes[i + 1];
        }
        --view->faceDataCount;
        view->faceData[2] = 0;
        view->faceSizes[2] = 0;
        LeaveRuntimeCriticalSection(&g_MainRuntime, 4);
        if (view->faceDataCount == 0)
            RunAnimationInterrupt(view->animationIds[0x2b], 4);
        return 1;
    }

    if (view->readyMissions.count != 0)
    {
        SceneAssetQueueView &primaryData = view->primaryData;
        if (view->readyMissions.Front() >= 0)
        {
            if (view->readyMissions.count == 1)
            {
                UploadAnimationTextureImage(&view->document->textures[2],
                    QueuedPointer(primaryData), view->primarySizes.Front(), 5);
                UploadAnimationTextureImageRegion(&view->document->textures[2],
                    QueuedPointer(view->secondaryData), view->secondarySizes.Front());
                view->document->textures[2].texture->PreLoad();
            }
            if (primaryData.count > 0 && primaryData.values[0].pointer)
                free(QueuedPointer(primaryData));
            if (view->secondaryData.count > 0 && view->secondaryData.values[0].pointer)
                free(QueuedPointer(view->secondaryData));
        }
        else
        {
            if (view->readyMissions.count == 1)
            {
                UploadAnimationTextureImage(&view->document->textures[2],
                    QueuedPointer(primaryData), view->primarySizes.Front(), 5);
                view->document->textures[2].texture->PreLoad();
            }
            if (primaryData.count > 0 && primaryData.values[0].pointer)
                free(QueuedPointer(primaryData));
        }
        EnterSceneAssetQueueCritical();
        view->readyMissions.Pop();
        primaryData.Pop();
        view->secondaryData.Pop();
        view->primarySizes.Pop();
        view->secondarySizes.Pop();
        LeaveSceneAssetQueueCritical();
        if (view->readyMissions.count == 0)
            RunAnimationInterrupt(view->animationIds[0x2a], 4);
        return 1;
    }

    if (view->readyPhotos.count != 0)
    {
        if (view->readyPhotos.count == 1)
        {
            ClearPhotoDetailAnimations();
            if (view->readyPhotos.Front() >= 0)
            {
                UploadBestShotPixels(view->document,
                    view->readyPhotos.Front() / 1000, view->readyPhotos.Front() % 1000);
                SetAnimationInterrupt(view->animationIds[0x6a], 1);
                CreateSceneAnimation(view, 0x6a);
                BestShotRecordView *record = GetBestShotRecord(
                    view->readyPhotos.Front() / 1000, view->readyPhotos.Front() % 1000);
                g_AnimationManager->FindVm(view->animationIds[0x6a])->
                    FormatRightAlignedText(0x008fdfef, 0, 0, 0, record->comment);
                RunAnimationInterrupt(view->animationIds[0x2a], 2);
                if (view->flags & 0x40)
                {
                    CameraVector position;
                    position.x = 396.0f;
                    position.y = 96.0f;
                    position.z = 0.0f;
                    record = GetBestShotRecord(view->readyPhotos.Front() / 1000,
                        view->selectedSceneIndex);
                    DrawPhotoDetails(&position,
                        reinterpret_cast<const unsigned char *>(&record->header) + 0x28, 0);
                }
            }
            else RunAnimationInterrupt(view->animationIds[0x2a], 3);
        }
        EnterSceneAssetQueueCritical();
        view->readyPhotos.Pop();
        LeaveSceneAssetQueueCritical();
        return 1;
    }
    return 0;
}
