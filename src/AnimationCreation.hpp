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
    CreatedAnimationLinkView childLink;
    unsigned char unknown01c[4];
    int layer;
    unsigned char unknown024[0x40 - 0x24];
    float scale040[2];
    float scaleX, scaleY;
    unsigned char unknown050[8];
    float scale058[2];
    unsigned char unknown060[0x70 - 0x60];
    StageTimerView scriptTime;
    unsigned char unknown084[0xe8 - 0x84];
    int tweenDuration0;
    unsigned char unknown0ec[0x134 - 0xec];
    int tweenDuration1;
    unsigned char unknown138[0x160 - 0x138];
    int tweenDuration2;
    unsigned char unknown164[0x1ac - 0x164];
    int tweenDuration3;
    unsigned char unknown1b0[0x1e8 - 0x1b0];
    int tweenDuration4;
    unsigned char unknown1ec[0x224 - 0x1ec];
    int tweenDuration5;
    unsigned char unknown228[0x270 - 0x228];
    int tweenDuration6;
    unsigned char unknown274[0x29c - 0x274];
    int tweenDuration7;
    unsigned char unknown2a0[0x2c8 - 0x2a0];
    int tweenDuration8;
    unsigned char unknown2cc[0x2f4 - 0x2cc];
    int tweenDuration9;
    unsigned char unknown2f8[0x304 - 0x2f8];
    D3DMATRIX transform;
    unsigned char unknown344[0x3c4 - 0x344];
    int lastInstructionTime;
    unsigned char unknown3c8[0x3ee - 0x3c8];
    short documentIndex, unknown3f0, scriptIndex;
    unsigned char *scriptBegin, *scriptCursor;
    AnimationSpriteView *sprite;
    AnimationDocumentView *document;
    unsigned char unknown404[0x42c - 0x404];
    CameraVector origin;
    CameraVector position;
    unsigned char unknown444[0x484 - 0x444];
    union
    {
        unsigned int flags;
        struct { unsigned short flagsLow, flagsHigh; };
    };
    unsigned int flags2;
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
typedef char CreatedAnimationTransformOffset[(offsetof(CreatedAnimationVmView, transform) == 0x304) ? 1 : -1];
typedef char CreatedAnimationLastTimeOffset[(offsetof(CreatedAnimationVmView, lastInstructionTime) == 0x3c4) ? 1 : -1];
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
