#pragma once

#include <stddef.h>

struct ScoreFileHeaderView
{
    unsigned char unknown000[4];
    unsigned int fileSize;
    unsigned char unknown008[8];
    int compressedSize, uncompressedSize;
};

struct ScoreRecordHeaderView
{
    unsigned short magic, version;
    unsigned int size, checksum;
};

struct ScoreProfileView
{
    unsigned char unknown000[8];
    unsigned int checksum;
    unsigned char unknown00c[0x474 - 0xc];
};

struct SceneScoreRecordView
{
    ScoreRecordHeaderView header;
    int sceneIndex;
    unsigned char unknown010[8];
    int character;
    unsigned char unknown01c[0x10];
    unsigned int photoMetricA, photoMetricB, bestShotChecksum;
    unsigned char unknown038[4];
    unsigned int photoMetricC;
    unsigned char unknown040[8];
};

struct BestShotRecordView
{
    unsigned char unknown000[5], componentCount;
    unsigned char unknown006[6];
    unsigned short width, height;
    unsigned char unknown010[8];
    unsigned short halfWidth, halfHeight;
    unsigned char unknown01c[0x90 - 0x1c];
    unsigned int checksum;
    char comment[0x50];
    unsigned char pendingSave, unknown0e5, unknown0e6[2];
    int photoIndex;
    unsigned char *rawFileData, *pixels;
};

// Partial manager view; allocation size and later members remain open.
struct ScoreDataView
{
    ScoreFileHeaderView *fileHeader;
    unsigned char *decompressedData;
    ScoreProfileView profile;
    SceneScoreRecordView scores[280];
    BestShotRecordView bestShots[280];

    void ReleaseBestShot(int character, int scene);
};

struct SelectedSceneView { int index, group, scene; };
struct AnimationDocumentView;
struct PhotoCameraView
{
    unsigned char unknown000[0xa3e4];
    AnimationDocumentView *document;
};

struct CapturedPhotoRecordView
{
    unsigned char unknown000[0x14];
    unsigned int metricA, metricB;
    unsigned char unknown01c[8];
    unsigned int metricC;
    unsigned char unknown028[0x64];
    unsigned int hasPixels;
    unsigned char unknown090[0xec - 0x90];
};

inline CapturedPhotoRecordView *CapturedPhotoAt(PhotoCameraView *camera, int index)
{
    return reinterpret_cast<CapturedPhotoRecordView *>(
        reinterpret_cast<unsigned char *>(camera) + 0xa90 + index * 0xec);
}

extern ScoreDataView *g_ScoreData;
extern SelectedSceneView *g_SelectedScene;
extern PhotoCameraView *g_PhotoCamera;
extern int g_ActiveCharacter, g_CurrentScene;
extern char g_SaveWorkingDirectory[], g_ReturnWorkingDirectory[];

int SaveBestShotData();
int __stdcall CaptureBestShotPixels(int index, PhotoCameraView *camera);
void __stdcall FixBestShotEdges(unsigned char *pixels, BestShotRecordView *record, int stride);
int __cdecl CloseSharedFileForWrite();

typedef char ScoreFileHeaderSize[(sizeof(ScoreFileHeaderView) == 0x18) ? 1 : -1];
typedef char ScoreProfileSize[(sizeof(ScoreProfileView) == 0x474) ? 1 : -1];
typedef char SceneScoreRecordSize[(sizeof(SceneScoreRecordView) == 0x48) ? 1 : -1];
typedef char BestShotRecordSize[(sizeof(BestShotRecordView) == 0xf4) ? 1 : -1];
typedef char BestShotChecksumOffset[(offsetof(BestShotRecordView, checksum) == 0x90) ? 1 : -1];
typedef char BestShotCommentOffset[(offsetof(BestShotRecordView, comment) == 0x94) ? 1 : -1];
typedef char BestShotPixelsOffset[(offsetof(BestShotRecordView, pixels) == 0xf0) ? 1 : -1];
typedef char ScoreDataScoresOffset[(offsetof(ScoreDataView, scores) == 0x47c) ? 1 : -1];
typedef char ScoreDataBestShotsOffset[(offsetof(ScoreDataView, bestShots) == 0x533c) ? 1 : -1];
typedef char PhotoDocumentOffset[(offsetof(PhotoCameraView, document) == 0xa3e4) ? 1 : -1];
typedef char CapturedPhotoStride[(sizeof(CapturedPhotoRecordView) == 0xec) ? 1 : -1];
