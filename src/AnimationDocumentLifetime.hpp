#pragma once
#include "AnimationDocument.hpp"
#include "AnimationRuntime.hpp"
#include <string.h>

struct AnimationDocumentSlotsView
{
    unsigned char unknown000[0x4bd0c0];
    AnimationDocumentView *documents[32];
};

struct AnimationDocumentStorageView
{
    AnimationDocumentView document;
    unsigned int unknown130;
    void *extraData;

    AnimationDocumentStorageView() { memset(this, 0, sizeof(*this)); }
};

AnimationDocumentView *__stdcall LoadAnimationDocumentNow(const char *filename);
AnimationDocumentView *__stdcall LoadAnimationDocumentSlot(int index,
    const char *filename);
AnimationDocumentView *__stdcall CreateAnimationDocument(
    AnimationDocumentSlotsView *manager, int index, const char *filename);
void __stdcall DestroyAnimationDocumentContents(AnimationDocumentView *document);

typedef char AnimationDocumentStorageSize[(sizeof(AnimationDocumentStorageView) == 0x138) ? 1 : -1];
typedef char AnimationDocumentExtraOffset[(offsetof(AnimationDocumentStorageView, extraData) == 0x134) ? 1 : -1];
