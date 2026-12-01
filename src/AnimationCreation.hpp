#pragma once
#include "AnimationDocument.hpp"
#include "CameraVector.hpp"

// Partial views specific to the document-animation creation path.
struct CreatedAnimationVmView;
struct CreatedAnimationLinkView
{
    CreatedAnimationVmView *vm;
    CreatedAnimationLinkView *next, *previous;
};

struct CreatedAnimationVmView
{
    int id;
    CreatedAnimationLinkView link;
    unsigned char unknown010[0x20 - 0x10];
    int layer;
    unsigned char unknown024[0x438 - 0x24];
    CameraVector position;
    unsigned char unknown444[0x488 - 0x444];
    unsigned int flags2;
};

struct AnimationCreationDocumentView
{
    AnimationDocumentView document;
    int creationCount;
};

typedef char CreatedAnimationLayerOffset[(offsetof(CreatedAnimationVmView, layer) == 0x20) ? 1 : -1];
typedef char CreatedAnimationPositionOffset[(offsetof(CreatedAnimationVmView, position) == 0x438) ? 1 : -1];
typedef char CreatedAnimationFlagsOffset[(offsetof(CreatedAnimationVmView, flags2) == 0x488) ? 1 : -1];
typedef char AnimationCreationCountOffset[(offsetof(AnimationCreationDocumentView, creationCount) == 0x130) ? 1 : -1];

CreatedAnimationVmView *AllocateAnimationVm();
void __stdcall InitializeDocumentAnimation(CreatedAnimationVmView *vm,
    AnimationDocumentView *document, int script);
void __stdcall InitializePositionedDocumentAnimation(CreatedAnimationVmView *vm,
    AnimationDocumentView *document, int script, const CameraVector *position);
int *__stdcall AppendActiveAnimation(int *id, CreatedAnimationVmView *vm);
int *__stdcall PrependActiveAnimation(int *id, CreatedAnimationVmView *vm);
int *__stdcall AppendSecondaryAnimation(int *id, CreatedAnimationVmView *vm);
int *__stdcall PrependSecondaryAnimation(int *id, CreatedAnimationVmView *vm);

int *__stdcall CreateDocumentAnimation(AnimationDocumentView *document, int *id,
    int script, int layer, unsigned int flags, const CameraVector *position);
