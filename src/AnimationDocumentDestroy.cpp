#include "AnimationDocumentLifetime.hpp"
#include "AnimationDocumentMarks.hpp"
#include "AnimationRuntime.hpp"
#include <stdlib.h>

void __stdcall DestroyAnimationDocumentContents(AnimationDocumentView *document)
{
    if (!document->data) return;
    MarkDocumentVms(reinterpret_cast<AnimationVmRemovalManagerView *>(g_AnimationManager), document);
    for (int i = 0; i < document->textureCount; ++i)
    {
        AnimationDocumentTextureView *texture = &document->textures[i];
        if (texture->texture)
        {
            texture->texture->Release();
            texture->texture = 0;
        }
        if (texture->source)
        {
            free(texture->source);
            texture->source = 0;
        }
    }
    if (document->textures)
    {
        free(document->textures);
        document->textures = 0;
    }
    if (document->sprites)
    {
        free(document->sprites);
        document->sprites = 0;
    }
    if (document->scripts)
    {
        free(document->scripts);
        document->scripts = 0;
    }
    AnimationDocumentStorageView *cleanup = reinterpret_cast<AnimationDocumentStorageView *>(document);
    if (cleanup->extraData)
    {
        free(cleanup->extraData);
        cleanup->extraData = 0;
    }
    if (document->data)
    {
        free(document->data);
        document->data = 0;
    }
}
