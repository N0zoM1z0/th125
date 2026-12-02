#pragma once

#include <stddef.h>

struct ScoreFileHeaderView
{
    unsigned int magic, fileSize;
    unsigned short version, unknown00a;
    unsigned int unknown00c;
    int compressedSize, uncompressedSize;
};

struct ScoreRecordHeaderView
{
    unsigned short magic, version;
    unsigned int size, checksum;
};

struct ScoreProfileView
{
    unsigned short magic, version;
    unsigned int size, checksum;
    char initialName[9];
    unsigned char unknown015[0x44 - 0x15];
    unsigned int flags;
    unsigned char unknown048[4];
    unsigned int unknown04c, unknown050;
    unsigned char unknown054[0x474 - 0x54];
};

// Serialized records contain four-byte-aligned 64-bit timestamps.
#pragma pack(push, 4)
struct SceneScoreRecordView
{
    ScoreRecordHeaderView header;
    int sceneIndex;
    unsigned char unknown010[8];
    int character;
    unsigned int unknown01c, attemptCount;
    unsigned char unknown024[8];
    __int64 capturedAt;
    unsigned int bestShotChecksum;
    unsigned int flags;
    int photoMetricC;
    unsigned char unknown040[8];
};

// Shared serialized prefix: copied from captures and written before comments.
struct PhotoFileHeaderView
{
    unsigned int magic;
    unsigned char formatCode, bytesPerPixel;
    unsigned char unknown006[6];
    unsigned short width, height;
    unsigned char unknown010[8];
    unsigned short halfWidth, halfHeight;
    __int64 capturedAt;
    unsigned char unknown024[8];
    int metricC;
    unsigned char unknown030[0x60];
    unsigned int checksum;
};

struct BestShotRecordView
{
    PhotoFileHeaderView header;
    char comment[0x50];
    unsigned char pendingSave, pixelsValidated, unknown0e6[2];
    int photoIndex;
    unsigned char *rawFileData, *pixels;
};

// Complete physical allocation; many individual member meanings remain open.
struct ScoreDataView
{
    ScoreFileHeaderView *fileHeader;
    unsigned char *decompressedData;
    ScoreProfileView profile;
    SceneScoreRecordView scores[280];
    BestShotRecordView bestShots[280];

    ScoreDataView();
    ~ScoreDataView();
    void ReleaseBestShot(int character, int scene);
};

#pragma pack(pop)

struct SelectedSceneView
{
    int index, group, scene;
    unsigned char unknown00c[0x74 - 0xc];
};
struct AnimationDocumentView;
struct PhotoCameraView
{
    unsigned char unknown000[0xa3e4];
    AnimationDocumentView *document;
};

// Partial native capture record; count and later member meanings remain open.
#pragma pack(push, 4)
struct CapturedPhotoRecordView
{
    PhotoFileHeaderView header;
    unsigned int hasPixels;
    unsigned char unknown098[4];
    char comment[0x50];
};

#pragma pack(pop)

inline CapturedPhotoRecordView *CapturedPhotoAt(PhotoCameraView *camera, int index)
{
    return reinterpret_cast<CapturedPhotoRecordView *>(
        reinterpret_cast<unsigned char *>(camera) + 0xa88 + index * 0xec);
}

extern ScoreDataView *g_ScoreData;
extern SelectedSceneView *g_SelectedScene;
extern SelectedSceneView *g_SceneGroups[];
extern PhotoCameraView *g_PhotoCamera;
extern char g_SaveWorkingDirectory[], g_ReturnWorkingDirectory[];

int SaveBestShotData();
int __stdcall LoadBestShotData(int group, int scene, int character);
int __stdcall UploadBestShotPixels(AnimationDocumentView *document, int character, int scene);
int __stdcall CaptureBestShotPixels(int index, PhotoCameraView *camera);
void __stdcall FixBestShotEdges(unsigned char *pixels, PhotoFileHeaderView *header, int stride);
int __cdecl CloseSharedFileForWrite();

typedef char ScoreFileHeaderSize[(sizeof(ScoreFileHeaderView) == 0x18) ? 1 : -1];
typedef char ScoreFileVersionOffset[(offsetof(ScoreFileHeaderView, version) == 8) ? 1 : -1];
typedef char ScoreFileCompressedSizeOffset[(offsetof(ScoreFileHeaderView, compressedSize) == 0x10) ? 1 : -1];
typedef char ScoreProfileSize[(sizeof(ScoreProfileView) == 0x474) ? 1 : -1];
typedef char SceneScoreRecordSize[(sizeof(SceneScoreRecordView) == 0x48) ? 1 : -1];
typedef char SceneScoreTimeOffset[(offsetof(SceneScoreRecordView, capturedAt) == 0x2c) ? 1 : -1];
typedef char PhotoHeaderSize[(sizeof(PhotoFileHeaderView) == 0x94) ? 1 : -1];
typedef char PhotoHeaderTimeOffset[(offsetof(PhotoFileHeaderView, capturedAt) == 0x1c) ? 1 : -1];
typedef char BestShotRecordSize[(sizeof(BestShotRecordView) == 0xf4) ? 1 : -1];
typedef char SceneDefinitionStride[(sizeof(SelectedSceneView) == 0x74) ? 1 : -1];
typedef char BestShotHeaderOffset[(offsetof(BestShotRecordView, header) == 0) ? 1 : -1];
typedef char CapturedPhotoHeaderOffset[(offsetof(CapturedPhotoRecordView, header) == 0) ? 1 : -1];
typedef char PhotoHeaderChecksumOffset[(offsetof(PhotoFileHeaderView, checksum) == 0x90) ? 1 : -1];
typedef char BestShotCommentOffset[(offsetof(BestShotRecordView, comment) == 0x94) ? 1 : -1];
typedef char BestShotPixelsOffset[(offsetof(BestShotRecordView, pixels) == 0xf0) ? 1 : -1];
typedef char ScoreDataScoresOffset[(offsetof(ScoreDataView, scores) == 0x47c) ? 1 : -1];
typedef char ScoreDataBestShotsOffset[(offsetof(ScoreDataView, bestShots) == 0x533c) ? 1 : -1];
typedef char PhotoDocumentOffset[(offsetof(PhotoCameraView, document) == 0xa3e4) ? 1 : -1];
typedef char CapturedPhotoStride[(sizeof(CapturedPhotoRecordView) == 0xec) ? 1 : -1];

typedef char ScoreDataSize[(sizeof(ScoreDataView) == 0x15e1c) ? 1 : -1];
typedef char ScoreProfileNameOffset[(offsetof(ScoreProfileView, initialName) == 0xc) ? 1 : -1];
typedef char ScoreProfileFlagsOffset[(offsetof(ScoreProfileView, flags) == 0x44) ? 1 : -1];
typedef char ScoreProfileDefaultsOffset[(offsetof(ScoreProfileView, unknown04c) == 0x4c) ? 1 : -1];

typedef char SceneScoreAttemptsOffset[(offsetof(SceneScoreRecordView, attemptCount) == 0x20) ? 1 : -1];
typedef char SceneScoreFlagsOffset[(offsetof(SceneScoreRecordView, flags) == 0x38) ? 1 : -1];
