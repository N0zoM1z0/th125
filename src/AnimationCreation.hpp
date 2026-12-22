#pragma once
#include "AnimationDocument.hpp"
#include "CameraVector.hpp"
#include "StageTimer.hpp"

// Partial views specific to the document-animation creation path.
struct AnimationVmId
{
    unsigned int value;
    AnimationVmId() {}
    AnimationVmId(unsigned int initial) : value(initial) {}

    AnimationVmId &operator++()
    {
        ++value;
        return *this;
    }
    bool operator!() const { return value == 0; }
};

struct CreatedAnimationVmView;
typedef void (__fastcall *AnimationVmRemovalCallback)(CreatedAnimationVmView *);
typedef int (__fastcall *AnimationVmUpdateCallback)(CreatedAnimationVmView *);
struct CreatedAnimationLinkView
{
    CreatedAnimationVmView *vm;
    CreatedAnimationLinkView *next, *previous;

    __forceinline void Reset(CreatedAnimationVmView *owner)
    {
        next = 0;
        previous = 0;
        vm = owner;
    }

    void InsertAfter(CreatedAnimationLinkView *node)
    {
        if (next)
        {
            node->next = next;
            next->previous = node;
        }
        next = node;
        node->previous = this;
    }
};

struct CreatedAnimationTimerView : StageTimerView
{
    CreatedAnimationTimerView() { flags &= ~1u; }
    __forceinline void Clear()
    {
        current = 0;
        fraction = 0.0f;
        previous = -999999;
    }
};

// Payload meanings remain open; timer and duration offsets are target-attested.
template<int ValueBytes> struct CreatedAnimationTweenView
{
    unsigned char values[ValueBytes];
    CreatedAnimationTimerView time;
    int duration, mode;
    __forceinline void Clear() { duration = 0; }
};

struct CreatedAnimationVmView
{
    int id;
    CreatedAnimationLinkView link;
    CreatedAnimationLinkView childLink;
    CreatedAnimationVmView *renderNext;
    int layer;
    CameraVector rotation;
    unsigned char unknown030[0x3c - 0x30];
    CreatedAnimationVmView *parent;
    float scale040[2];
    float scaleX, scaleY;
    unsigned char unknown050[8];
    float scale058[2];
    unsigned char unknown060[0x70 - 0x60];
    CreatedAnimationTimerView scriptTime;
    unsigned char unknown084[0xa4 - 0x84];
    CreatedAnimationTweenView<0x30> tween0, tween1;
    CreatedAnimationTweenView<0x10> tween2;
    CreatedAnimationTweenView<0x30> tween3;
    CreatedAnimationTweenView<0x20> tween4, tween5;
    CreatedAnimationTweenView<0x30> tween6;
    CreatedAnimationTweenView<0x10> tween7, tween8, tween9;
    unsigned char unknown2fc[0x304 - 0x2fc];
    D3DMATRIX transform;
    unsigned char unknown344[0x3c4 - 0x344];
    int default3c4;
    unsigned char unknown3c8[0x3d0 - 0x3c8];
    CreatedAnimationTimerView eventTime;
    unsigned char unknown3e4[8];
    short spriteIndex;
    short documentIndex, unknown3f0, scriptIndex;
    unsigned char *scriptBegin, *scriptCursor;
    AnimationSpriteView *sprite;
    AnimationDocumentView *document;
    unsigned char unknown404[0x42c - 0x404];
    CameraVector origin;
    CameraVector position;
    CameraVector position2;
    unsigned char unknown450[0x480 - 0x450];
    void *ownedBuffer;
    union
    {
        unsigned int flags;
        struct { unsigned short flagsLow, flagsHigh; };
    };
    unsigned int flags2;
    unsigned char unknown48c[4];
    AnimationVmUpdateCallback updateCallback;
    unsigned char unknown494[4];
    AnimationVmRemovalCallback removalCallback;
    unsigned char unknown49c[0x4bc - 0x49c];

    CreatedAnimationVmView();
    ~CreatedAnimationVmView();
    int Advance();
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
typedef char CreatedAnimationDefaultOffset[(offsetof(CreatedAnimationVmView, default3c4) == 0x3c4) ? 1 : -1];
typedef char CreatedAnimationTween0DurationOffset[(offsetof(CreatedAnimationVmView, tween0) + offsetof(CreatedAnimationTweenView<0x30>, duration) == 0xe8) ? 1 : -1];
typedef char CreatedAnimationEventTimeOffset[(offsetof(CreatedAnimationVmView, eventTime) == 0x3d0) ? 1 : -1];
typedef char CreatedAnimationSpriteIndexOffset[(offsetof(CreatedAnimationVmView, spriteIndex) == 0x3ec) ? 1 : -1];
typedef char CreatedAnimationOwnedBufferOffset[(offsetof(CreatedAnimationVmView, ownedBuffer) == 0x480) ? 1 : -1];
typedef char CreatedAnimationParentOffset[(offsetof(CreatedAnimationVmView, parent) == 0x3c) ? 1 : -1];
typedef char CreatedAnimationRenderNextOffset[(offsetof(CreatedAnimationVmView, renderNext) == 0x1c) ? 1 : -1];
typedef char CreatedAnimationUpdateCallbackOffset[(offsetof(CreatedAnimationVmView, updateCallback) == 0x490) ? 1 : -1];
typedef char CreatedAnimationRemovalCallbackOffset[(offsetof(CreatedAnimationVmView, removalCallback) == 0x498) ? 1 : -1];
typedef char CreatedAnimationSize[(sizeof(CreatedAnimationVmView) == 0x4bc) ? 1 : -1];
typedef char AnimationCreationCountOffset[(offsetof(AnimationCreationDocumentView, creationCount) == 0x130) ? 1 : -1];

CreatedAnimationVmView *AllocateAnimationVm();
void __stdcall ResetCreatedAnimationVm(CreatedAnimationVmView *vm);
void __stdcall InitializeDocumentAnimation(CreatedAnimationVmView *vm,
    AnimationDocumentView *document, int script);
void __stdcall InitializePositionedDocumentAnimation(CreatedAnimationVmView *vm,
    AnimationDocumentView *document, int script, const CameraVector *position);
AnimationVmId __stdcall AppendActiveAnimation(CreatedAnimationVmView *vm);
AnimationVmId __stdcall PrependActiveAnimation(CreatedAnimationVmView *vm);
AnimationVmId __stdcall AppendSecondaryAnimation(CreatedAnimationVmView *vm);
AnimationVmId __stdcall PrependSecondaryAnimation(CreatedAnimationVmView *vm);

AnimationVmId __stdcall CreateDocumentAnimation(AnimationDocumentView *document,
    int script, int layer, unsigned int flags, const CameraVector *position);

// Game code reaches the creator through this inline layer; inlining its
// by-value result is why callers copy the new id back from their stack
// temporary rather than through the returned pointer.
inline AnimationVmId SpawnDocumentAnimation(AnimationDocumentView *document,
    int script, int layer, unsigned int flags, const CameraVector *position)
{
    return CreateDocumentAnimation(document, script, layer, flags, position);
}
AnimationVmId __stdcall CreatePlacedChildDocumentAnimation(AnimationDocumentView *document,
    int script, CreatedAnimationVmView *parent);
AnimationVmId __stdcall CreateChildDocumentAnimation(AnimationDocumentView *document,
    int script, CreatedAnimationVmView *parent, unsigned int flags);
AnimationVmId __stdcall CreateSecondaryDocumentAnimation(AnimationDocumentView *document, int script);
