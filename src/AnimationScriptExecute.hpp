#pragma once
#include <stddef.h>
#include <D3d9.h>
#include "AnimationCreation.hpp"
#include "StageTween.hpp"

// Field view of the animation VM as the script executor uses it.
struct AnimationColorValue
{
    int r, g, b;
    AnimationColorValue() {}
    AnimationColorValue(int first, int second, int third) : r(first), g(second), b(third) {}
    AnimationColorValue operator+(const AnimationColorValue &other) const;
    AnimationColorValue operator-(const AnimationColorValue &other) const;
    AnimationColorValue operator*(float scale) const;
};

struct AnimationFloatPair
{
    float x, y;
    AnimationFloatPair() {}
    AnimationFloatPair(float first, float second) : x(first), y(second) {}
    AnimationFloatPair operator+(const AnimationFloatPair &other) const;
    AnimationFloatPair operator-(const AnimationFloatPair &other) const;
    AnimationFloatPair operator*(float scale) const;
};

template<class Value> struct AnimationTween
{
    Value initial, target, control1, control2;
    StageTimerView time;
    int duration, mode;

    float Factor() const;
};

struct AnimationColorBytes
{
    unsigned char blue, green, red;
    AnimationColorBytes() {}
    AnimationColorBytes(const AnimationColorBytes &other)
        : blue(other.blue), green(other.green), red(other.red) {}
    AnimationColorBytes(int r, int g, int b)
    {
        red = static_cast<unsigned char>(r);
        blue = static_cast<unsigned char>(b);
        green = static_cast<unsigned char>(g);
    }
};

// Draw and dirty state packed into the VM's two flag words.
struct AnimationScriptFlags
{
    unsigned int visible : 1;
    unsigned int unknown1 : 1;
    unsigned int rotationDirty : 1;
    unsigned int scaleDirty : 1;
    unsigned int scale2Dirty : 1;
    unsigned int blend : 3;
    unsigned int unknown8 : 1;
    unsigned int placedByPosition : 1;
    unsigned int flipX : 1;
    unsigned int flipY : 1;
    unsigned int unknown12 : 1;
    unsigned int waiting : 1;
    unsigned int followSharedOffset : 1;
    unsigned int unknown15 : 1;
    unsigned int colorMode : 2;
    unsigned int unknown18 : 1;
    unsigned int frozen : 1;
    unsigned int anchorX : 2;
    unsigned int anchorY : 2;
    unsigned int drawMode : 5;
    unsigned int unknown29 : 1;
    unsigned int unknown30 : 1;
    unsigned int unknown31 : 1;
};

struct AnimationScriptFlags2
{
    unsigned int ownTimeScale : 1;
    unsigned int alternateRandom : 1;
    unsigned int unknown2 : 1;
    unsigned int unknown3 : 2;
    unsigned int screenUv : 1;
    unsigned int pauseMode : 2;
    unsigned int unknown8 : 1;
    unsigned int unknown9 : 23;
};

struct AnimationStripVertex
{
    CameraVector position;
    float rhw;
    D3DCOLOR color;
    float u, v;
};

struct AnimationScriptInstruction
{
    short opcode;
    unsigned short size;
    short time;
    unsigned short argumentFlags;
    union Argument
    {
        int i;
        float f;
        unsigned char b;
        unsigned short w;
    } arguments[1];
};

struct AnimationScriptVm;
typedef int (__fastcall *AnimationVmTickCallback)(AnimationScriptVm *);
typedef int (__fastcall *AnimationVmSpriteCallback)(AnimationScriptVm *, int);

struct AnimationScriptVm
{
    unsigned char unknown000[0x20];
    int layer;
    CameraVector rotation;
    CameraVector angularVelocity;
    AnimationScriptVm *parent;
    AnimationFloatPair scale, unknown048, scaleGrowth, scale2;
    AnimationFloatPair scriptSize;
    AnimationFloatPair uvScroll;
    StageTimerView scriptTime;
    AnimationFloatPair uv[4];
    AnimationTween<CameraVector> positionTween;
    AnimationTween<AnimationColorValue> colorTween;
    AnimationTween<int> alphaTween;
    AnimationTween<CameraVector> rotationTween;
    AnimationTween<AnimationFloatPair> scaleTween, scale2Tween;
    AnimationTween<AnimationColorValue> color2Tween;
    AnimationTween<int> alpha2Tween;
    AnimationTween<float> scrollXTween, scrollYTween;
    AnimationFloatPair uvVelocity;
    D3DMATRIX transform;
    unsigned char unknown344[0x3c4 - 0x344];
    union
    {
        D3DCOLOR color;
        struct { unsigned char blue, green, red, alpha; };
    };
    union
    {
        D3DCOLOR color2;
        struct { unsigned char blue2, green2, red2, alpha2; };
    };
    short pendingInterrupt;
    short unknown3ce;
    StageTimerView returnTime;
    AnimationScriptInstruction *returnCursor;
    int spriteTime;
    unsigned char unknown3ec[8];
    unsigned char *scriptBegin;
    AnimationScriptInstruction *cursor;
    AnimationSpriteView *sprite;
    AnimationDocumentView *document;
    int integerRegisters[4];
    float floatRegisters[4];
    int integerParameters[2];
    CameraVector origin;
    CameraVector position;
    CameraVector position2;
    unsigned char unknown450[0x480 - 0x450];
    AnimationStripVertex *strip;
    union
    {
        unsigned int flags;
        AnimationScriptFlags bits;
    };
    union
    {
        unsigned int flags2;
        AnimationScriptFlags2 bits2;
    };
    unsigned char unknown48c[0x490 - 0x48c];
    AnimationVmTickCallback frameCallback, drawCallback;
    unsigned char unknown498[0x4b0 - 0x498];
    AnimationVmTickCallback tickCallback;
    AnimationVmSpriteCallback spriteCallback;
};

typedef char AnimationScriptRotationOffset[(offsetof(AnimationScriptVm, rotation) == 0x24) ? 1 : -1];
typedef char AnimationScriptTimeOffset[(offsetof(AnimationScriptVm, scriptTime) == 0x70) ? 1 : -1];
typedef char AnimationScriptPositionTweenOffset[(offsetof(AnimationScriptVm, positionTween) == 0xa4) ? 1 : -1];
typedef char AnimationScriptRotationTweenOffset[(offsetof(AnimationScriptVm, rotationTween) == 0x168) ? 1 : -1];
typedef char AnimationScriptScrollTweenOffset[(offsetof(AnimationScriptVm, scrollXTween) == 0x2a4) ? 1 : -1];
typedef char AnimationScriptTransformOffset[(offsetof(AnimationScriptVm, transform) == 0x304) ? 1 : -1];
typedef char AnimationScriptColorOffset[(offsetof(AnimationScriptVm, color) == 0x3c4) ? 1 : -1];
typedef char AnimationScriptCursorOffset[(offsetof(AnimationScriptVm, cursor) == 0x3f8) ? 1 : -1];
typedef char AnimationScriptRegisterOffset[(offsetof(AnimationScriptVm, integerRegisters) == 0x404) ? 1 : -1];
typedef char AnimationScriptPositionOffset[(offsetof(AnimationScriptVm, position2) == 0x444) ? 1 : -1];
typedef char AnimationScriptStripOffset[(offsetof(AnimationScriptVm, strip) == 0x480) ? 1 : -1];
typedef char AnimationScriptCallbackOffset[(offsetof(AnimationScriptVm, tickCallback) == 0x4b0) ? 1 : -1];

// Interpolators and transition starters (AnimationTween.cpp).
AnimationColorValue __stdcall StepAnimationColorTween(AnimationTween<AnimationColorValue> *self);
int __stdcall StepAnimationAlphaTween(AnimationTween<int> *self);
AnimationFloatPair __stdcall StepAnimationScaleTween(AnimationTween<AnimationFloatPair> *self);
void __stdcall StartAnimationAlphaTween(AnimationScriptVm *vm, int duration, unsigned char mode,
    unsigned char initial, unsigned char target);
void __stdcall StartAnimationColorTween(AnimationScriptVm *vm, int duration, unsigned char mode,
    const AnimationColorBytes *initial, const AnimationColorBytes *target);
void __stdcall StartAnimationColor2Tween(AnimationScriptVm *vm, int duration, unsigned char mode,
    const AnimationColorBytes *initial, const AnimationColorBytes *target);
void __stdcall StartAnimationAlpha2Tween(AnimationScriptVm *vm, int duration, unsigned char mode,
    unsigned char initial, unsigned char target);
void __stdcall StartAnimationScaleTween(AnimationScriptVm *vm, int duration, unsigned char mode,
    const AnimationFloatPair *initial, const AnimationFloatPair *target);
void __stdcall StartAnimationScale2Tween(AnimationScriptVm *vm, int duration, unsigned char mode,
    const AnimationFloatPair *initial, const AnimationFloatPair *target);
void __stdcall ResetStageVectorTweenTime(StageVectorTween *self);
void __stdcall ResetStageScalarTweenTime(AnimationTween<float> *self);
void __stdcall CopyStageTimer(StageTimerView *self, StageTimerView source);
void __stdcall SubtractStageTimer(StageTimerView *self, int frames);

int __stdcall BuildAnimationWarpEffect(AnimationScriptVm *vm);
// Out-of-line single-precision wrappers the interpreter calls.
float __stdcall AnimationSine(float angle);
float __stdcall AnimationCosine(float angle);
float __stdcall AnimationTangent(float angle);
