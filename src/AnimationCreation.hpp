#pragma once
#include "AnimationDocument.hpp"
#include "CameraVector.hpp"
#include "StageTimer.hpp"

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
    unsigned char unknown024[0x48 - 0x24];
    float scaleX, scaleY;
    unsigned char unknown050[0x70 - 0x50];
    StageTimerView scriptTime;
    unsigned char unknown084[0x3ee - 0x84];
    short documentIndex, unknown3f0, scriptIndex;
    unsigned char *scriptBegin, *scriptCursor;
    AnimationSpriteView *sprite;
    AnimationDocumentView *document;
    unsigned char unknown404[0x42c - 0x404];
    CameraVector origin;
    CameraVector position;
    unsigned char unknown444[0x484 - 0x444];
    unsigned int flags, flags2;
    unsigned char unknown48c[0x4bc - 0x48c];
};

struct AnimationCreationDocumentView
{
    AnimationDocumentView document;
    int creationCount;
};

typedef char CreatedAnimationLayerOffset[(offsetof(CreatedAnimationVmView, layer) == 0x20) ? 1 : -1];
typedef char CreatedAnimationPositionOffset[(offsetof(CreatedAnimationVmView, position) == 0x438) ? 1 : -1];
typedef char CreatedAnimationFlagsOffset[(offsetof(CreatedAnimationVmView, flags2) == 0x488) ? 1 : -1];
typedef char CreatedAnimationScriptOffset[(offsetof(CreatedAnimationVmView, scriptBegin) == 0x3f4) ? 1 : -1];
typedef char CreatedAnimationTimerOffset[(offsetof(CreatedAnimationVmView, scriptTime) == 0x70) ? 1 : -1];
typedef char CreatedAnimationSize[(sizeof(CreatedAnimationVmView) == 0x4bc) ? 1 : -1];
typedef char AnimationCreationCountOffset[(offsetof(AnimationCreationDocumentView, creationCount) == 0x130) ? 1 : -1];

CreatedAnimationVmView *AllocateAnimationVm();
void __stdcall ResetCreatedAnimationVm(CreatedAnimationVmView *vm);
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
