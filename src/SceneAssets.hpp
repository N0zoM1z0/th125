#pragma once
#include <stddef.h>

union SceneAssetValue
{
    unsigned int word;
    unsigned char *pointer;
};

struct SceneAssetQueueView
{
    SceneAssetValue values[16];
    int count, capacity;

    int Front() const { return count > 0 ? static_cast<int>(values[0].word) : 0; }
    int PushPointer(unsigned char *value);
    int PushWord(unsigned int value);
    int Pop();
};

// Partial scene-menu view; later members and allocation size remain open.
struct SceneAssetsView
{
    unsigned char unknown000[0x65e0];
    unsigned int flags;
    unsigned char unknown65e4[8];
    SceneAssetQueueView photoRequests;
    SceneAssetQueueView photoEvictions;
    unsigned char unknown667c[4];
    SceneAssetQueueView readyPhotos;
    SceneAssetQueueView primaryData;
    SceneAssetQueueView primarySizes;
    SceneAssetQueueView secondaryData;
    SceneAssetQueueView secondarySizes;
    SceneAssetQueueView missionRequests;
    SceneAssetQueueView secondaryMissionRequests;
    SceneAssetQueueView readyMissions;
    int faceRequests[3], faceRequestCount;
    unsigned char unknown68d0[12];
    int faceDataCount;
    unsigned char *faceData[3];
    unsigned int faceSizes[3];
};

extern SceneAssetsView *g_SceneAssets;
void ProcessSceneAssetQueue();

typedef char SceneAssetQueueSize[(sizeof(SceneAssetQueueView) == 0x48) ? 1 : -1];
typedef char ScenePhotoRequestOffset[(offsetof(SceneAssetsView, photoRequests) == 0x65ec) ? 1 : -1];
typedef char ScenePhotoEvictionOffset[(offsetof(SceneAssetsView, photoEvictions) == 0x6634) ? 1 : -1];
typedef char ScenePhotoReadyOffset[(offsetof(SceneAssetsView, readyPhotos) == 0x6680) ? 1 : -1];
typedef char ScenePrimaryDataOffset[(offsetof(SceneAssetsView, primaryData) == 0x66c8) ? 1 : -1];
typedef char ScenePrimarySizesOffset[(offsetof(SceneAssetsView, primarySizes) == 0x6710) ? 1 : -1];
typedef char SceneSecondaryDataOffset[(offsetof(SceneAssetsView, secondaryData) == 0x6758) ? 1 : -1];
typedef char SceneSecondarySizesOffset[(offsetof(SceneAssetsView, secondarySizes) == 0x67a0) ? 1 : -1];
typedef char SceneMissionRequestOffset[(offsetof(SceneAssetsView, missionRequests) == 0x67e8) ? 1 : -1];
typedef char SceneSecondaryMissionOffset[(offsetof(SceneAssetsView, secondaryMissionRequests) == 0x6830) ? 1 : -1];
typedef char SceneMissionReadyOffset[(offsetof(SceneAssetsView, readyMissions) == 0x6878) ? 1 : -1];
typedef char SceneFaceRequestOffset[(offsetof(SceneAssetsView, faceRequests) == 0x68c0) ? 1 : -1];
typedef char SceneFaceDataCountOffset[(offsetof(SceneAssetsView, faceDataCount) == 0x68dc) ? 1 : -1];
typedef char SceneFaceDataOffset[(offsetof(SceneAssetsView, faceData) == 0x68e0) ? 1 : -1];
typedef char SceneFaceSizesOffset[(offsetof(SceneAssetsView, faceSizes) == 0x68ec) ? 1 : -1];
