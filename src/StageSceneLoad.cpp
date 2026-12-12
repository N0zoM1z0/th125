#include "StageSceneLoad.hpp"
#include "StageScriptCursor.hpp"
#include "AnimationDocumentLifetime.hpp"
#include "AnimationCreation.hpp"
#include "ResourceFile.hpp"
#include "ErrorLog.hpp"
#include <stdlib.h>
#include <string.h>

namespace
{
struct StageSceneBlobHeader
{
    short objectCount, vmCount;
    unsigned int instancesOffset, scriptOffset, unknown00c;
    char animationFilename[128];
};
struct StageSceneSourceView
{
    unsigned char unknown000[0x10];
    StageSceneBlobHeader *data;
    StageObjectHeaderView **objects;
    unsigned char *instances, *scriptBase;
    unsigned char unknown020[0x1c4 - 0x20];
    AnimationDocumentView *document;
    CreatedAnimationVmView *animations;
    unsigned char unknown1cc[0x362c - 0x1cc];
    unsigned int variant;
    unsigned char unknown3630[0x365c - 0x3630];
    unsigned char *source;
    unsigned int sourceSize;
};
typedef char StageBlobSize[(sizeof(StageSceneBlobHeader) == 0x90) ? 1 : -1];
typedef char StageSourceOffset[(offsetof(StageSceneSourceView, source) == 0x365c) ? 1 : -1];
typedef char StageSourceSizeOffset[(offsetof(StageSceneSourceView, sourceSize) == 0x3660) ? 1 : -1];
}

extern char g_StageSceneFilename[];
extern const char g_StageAnimationLoadError[];

int __stdcall LoadStageSceneStorage(StageScriptView *self, const char *filename)
{
    StageSceneSourceView *storage = reinterpret_cast<StageSceneSourceView *>(self);
    if (!storage->source)
    {
        g_StageSceneFilename[0] = 0;
        strcat(g_StageSceneFilename, filename);
        storage->source = LoadResourceFile(g_StageSceneFilename, &storage->sourceSize, 0);
        if (!storage->source) return -1;
    }
    unsigned int allocationSize = storage->sourceSize;
    storage->data = static_cast<StageSceneBlobHeader *>(malloc(allocationSize));
    unsigned int copySize = storage->sourceSize;
    const unsigned char *source = storage->source;
    memcpy(storage->data, source, copySize);
    storage->document = LoadAnimationDocumentSlot((storage->variant & 1) + 3,
        storage->data->animationFilename);
    if (!storage->document)
    {
        AppendLog(&g_RuntimeLog.buffer, g_StageAnimationLoadError);
        return -1;
    }
    StageSceneBlobHeader *data = storage->data;
    storage->objects = reinterpret_cast<StageObjectHeaderView **>(data + 1);
    storage->instances = reinterpret_cast<unsigned char *>(data) + data->instancesOffset;
    storage->scriptBase = reinterpret_cast<unsigned char *>(data) + data->scriptOffset;
    for (int index = 0; index < storage->data->objectCount; ++index)
        storage->objects[index] = reinterpret_cast<StageObjectHeaderView *>(
            reinterpret_cast<unsigned char *>(storage->data) + reinterpret_cast<size_t>(storage->objects[index]));
    int vmCount = storage->data->vmCount;
    storage->animations = static_cast<CreatedAnimationVmView *>(
        malloc(vmCount * sizeof(CreatedAnimationVmView)));
    return 0;
}
