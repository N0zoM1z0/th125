#include "SceneAssets.hpp"
#include "SceneAssetRuntime.hpp"
#include "BestShotData.hpp"
#include "ResourceFile.hpp"
#include <stdio.h>

void ProcessSceneAssetQueue()
{
    SceneAssetsView *view = g_SceneAssets;
    char path[256];
    while (!((g_MainRuntime.flags & 0x180) || (view->flags & 0x20) || SceneAssetExitRequested()))
    {
        EnterSceneAssetQueueCritical();
        if (!view->photoRequests.count && !view->missionRequests.count && !view->faceRequestCount)
        {
            LeaveSceneAssetQueueCritical();
            Sleep(1);
            continue;
        }
        LeaveSceneAssetQueueCritical();

        if (view->faceRequestCount > 0)
        {
            int face = view->faceRequests[0];
            if (face < 100) sprintf(path, "pl00_%.2d.png", face);
            else sprintf(path, "pl01_%.2d.png", face - 100);
            view->faceData[view->faceDataCount] =
                LoadResourceFile(path, &view->faceSizes[view->faceDataCount], 0);
            EnterSceneAssetQueueCritical();
            ++view->faceDataCount;
            LeaveSceneAssetQueueCritical();
            EnterSceneAssetQueueCritical();
            for (int i = 0; i < 2; ++i) view->faceRequests[i] = view->faceRequests[i + 1];
            --view->faceRequestCount;
            view->faceRequests[2] = 0;
            LeaveSceneAssetQueueCritical();
        }
        else if (view->photoRequests.count != 0)
        {
            EnterSceneAssetQueueCritical();
            int evicted = view->photoEvictions.Pop();
            LeaveSceneAssetQueueCritical();
            g_ScoreData->ReleaseBestShot((evicted >> 16) & 0xff,
                g_SceneGroups[(evicted >> 8) & 0xff][evicted & 0xff].index);
            int code = view->photoRequests.Front();
            int character = code >> 16;
            if (LoadBestShotData((code >> 8) & 0xff, code & 0xff, character & 0xff) == 0)
            {
                while (view->readyPhotos.count != 0)
                {
                    Sleep(10);
                    if ((g_MainRuntime.flags & 0x180) || (view->flags & 0x20) || SceneAssetExitRequested()) break;
                }
                EnterSceneAssetQueueCritical();
                if (view->readyPhotos.count < view->readyPhotos.capacity)
                {
                    int characterModuloBase = 255;
                    view->readyPhotos.values[view->readyPhotos.count].word =
                        (character % characterModuloBase) * 1000 +
                        g_SceneGroups[(code >> 8) & 0xff][code & 0xff].index;
                    ++view->readyPhotos.count;
                }
                LeaveSceneAssetQueueCritical();
            }
            else
            {
                while (view->readyPhotos.count != 0)
                {
                    Sleep(10);
                    if ((g_MainRuntime.flags & 0x180) || (view->flags & 0x20) || SceneAssetExitRequested()) break;
                }
                EnterSceneAssetQueueCritical();
                if (view->readyPhotos.count < view->readyPhotos.capacity)
                {
                    view->readyPhotos.values[view->readyPhotos.count].word = 0xffffffffu;
                    ++view->readyPhotos.count;
                }
                LeaveSceneAssetQueueCritical();
            }
            EnterSceneAssetQueueCritical();
            view->photoRequests.Pop();
            LeaveSceneAssetQueueCritical();
        }
        else if (view->missionRequests.count != 0)
        {
            int mission = view->missionRequests.Front();
            unsigned int primarySize, secondarySize;
            unsigned char *primary, *secondary;
            if (mission >= 0)
            {
                sprintf(path, "mission%.3d.png", mission);
                primary = LoadResourceFile(path, &primarySize, 0);
                if (primary)
                {
                    sprintf(path, "mission%.3d.png", view->secondaryMissionRequests.Front() + 100);
                    secondary = LoadResourceFile(path, &secondarySize, 0);
                    while (view->primaryData.count != 0)
                    {
                        Sleep(10);
                        if ((g_MainRuntime.flags & 0x180) || (view->flags & 0x20) || SceneAssetExitRequested()) break;
                    }
                    EnterRuntimeCriticalSection(&g_MainRuntime, 4);
                    view->primaryData.PushPointer(primary);
                    view->primarySizes.PushWord(primarySize);
                    view->secondaryData.PushPointer(secondary);
                    view->secondarySizes.PushWord(secondarySize);
                    view->readyMissions.PushWord(mission);
                    LeaveRuntimeCriticalSection(&g_MainRuntime, 4);
                }
            }
            else
            {
                sprintf(path, "mission_%.2d.png", -mission);
                primary = LoadResourceFile(path, &primarySize, 0);
                if (primary)
                {
                    while (view->primaryData.count != 0)
                    {
                        Sleep(10);
                        if ((g_MainRuntime.flags & 0x180) || (view->flags & 0x20) || SceneAssetExitRequested()) break;
                    }
                    EnterRuntimeCriticalSection(&g_MainRuntime, 4);
                    view->primaryData.PushPointer(primary);
                    view->primarySizes.PushWord(primarySize);
                    view->secondaryData.PushWord(0);
                    view->secondarySizes.PushWord(0);
                    view->readyMissions.PushWord(mission);
                    LeaveRuntimeCriticalSection(&g_MainRuntime, 4);
                }
            }
            EnterSceneAssetQueueCritical();
            view->missionRequests.Pop();
            view->secondaryMissionRequests.Pop();
            LeaveSceneAssetQueueCritical();
        }
    }
    FinishSceneAssetWorker();
}
