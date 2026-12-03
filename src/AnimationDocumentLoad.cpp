#include "AnimationDocumentLifetime.hpp"
#include "ResourceFile.hpp"
#include "ErrorLog.hpp"
#include "MainRuntime.hpp"
#include <stdio.h>
#include <stdlib.h>

// The pinned function at 0x461690 is a single RET; it receives no exact credit.
void __cdecl TraceAnimationLoad(...) {}

AnimationDocumentView *__stdcall CreateAnimationDocument(
    AnimationDocumentSlotsView *manager, int index, const char *filename)
{
    TraceAnimationLoad(g_AnimationLoadTraceFormat, filename);
    if (index >= 32)
    {
        AppendErrorLog(&g_RuntimeLog, g_AnimationSlotError);
        return 0;
    }
    char path[260];
    sprintf(path, "%s", filename);
    AnimationChunkHeaderView *data = reinterpret_cast<AnimationChunkHeaderView *>(
        LoadResourceFile(path, 0, 0));
    int chunkIndex = 0;
    AnimationDocumentStorageView *storage = new AnimationDocumentStorageView;
    AnimationDocumentView *file = reinterpret_cast<AnimationDocumentView *>(storage);
    manager->documents[index] = file;
    if (!data) return 0;
    file->index = index;
    file->data = data;
    strcpy(file->filename, filename);

    AnimationChunkHeaderView *chunk = data;
    int chunks = 1;
    int scripts = data->scriptCount;
    int sprites = data->spriteCount;
    while (chunk->nextOffset)
    {
        chunk = reinterpret_cast<AnimationChunkHeaderView *>(
            reinterpret_cast<unsigned char *>(chunk) + chunk->nextOffset);
        scripts += chunk->scriptCount;
        sprites += chunk->spriteCount;
        ++chunks;
    }
    file->textureCount = chunks;
    file->textures = static_cast<AnimationDocumentTextureView *>(
        malloc(chunks * sizeof(*file->textures)));
    memset(file->textures, 0, chunks * sizeof(*file->textures));
    file->sprites = static_cast<AnimationSpriteView *>(malloc(sprites * sizeof(*file->sprites)));
    file->scripts = static_cast<unsigned char **>(malloc(scripts * sizeof(*file->scripts)));
    file->spriteCount = sprites;
    file->scriptCount = scripts;

    chunk = data;
    for (;;)
    {
        if (!chunk)
        {
            AppendErrorLog(&g_RuntimeLog, g_AnimationChunkError);
            return 0;
        }
        if (LoadAnimationChunkSource(file, chunkIndex, chunk) < 0) return 0;
        ++chunkIndex;
        if (!chunk->nextOffset) return file;
        chunk = reinterpret_cast<AnimationChunkHeaderView *>(
            reinterpret_cast<unsigned char *>(chunk) + chunk->nextOffset);
    }
}

AnimationDocumentView *__stdcall LoadAnimationDocumentSlot(int index,
    const char *filename)
{
    AnimationDocumentSlotsView *manager = reinterpret_cast<AnimationDocumentSlotsView *>(g_AnimationManager);
    if (manager->documents[index])
    {
        TraceAnimationLoad(g_AnimationCachedTraceFormat, filename);
        return manager->documents[index];
    }
    AnimationDocumentView *file = CreateAnimationDocument(manager, index, filename);
    if (!file) return 0;
    file->busy = 1;
    do
    {
        if (g_MainRuntime.flags & 0x180) break;
        Sleep(1);
    } while (file->busy);
    TraceAnimationLoad(g_AnimationReadyTraceFormat, filename);
    return file;
}

extern const char g_AnimationImmediateTraceFormat[];

AnimationDocumentView *__stdcall LoadAnimationDocumentNow(const char *filename)
{
    AnimationDocumentSlotsView *manager = reinterpret_cast<AnimationDocumentSlotsView *>(g_AnimationManager);
    TraceAnimationLoad(g_AnimationImmediateTraceFormat, filename);
    AnimationDocumentView *file = CreateAnimationDocument(manager, 23, filename);
    if (file)
    {
        file->busy = 1;
        while (file->busy)
            file = AdvanceAnimationDocument(file);
    }
    return file;
}
