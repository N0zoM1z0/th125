#pragma once
#include <stddef.h>
#include <Windows.h>

struct AnimationVmView;
struct AnimationSpriteView;
struct AnimationVmLinkView
{
    AnimationVmView *vm;
    AnimationVmLinkView *next;
};

typedef void (__fastcall *AnimationInterruptCallback)(AnimationVmView *, int);

// Partial views of the fields used by lookup and interrupt dispatch.
struct AnimationVmView
{
    int id;
    unsigned char unknown004[0x10];
    AnimationVmLinkView *children;
    int childInterruptMode;
    unsigned char unknown01c[0x3cc - 0x1c];
    short pendingInterrupt;
    unsigned char unknown3ce[0x3fc - 0x3ce];
    AnimationSpriteView *sprite;
    unsigned char unknown400[0x484 - 0x400];
    unsigned int flags, flags2;
    unsigned char unknown48c[0x49c - 0x48c];
    AnimationInterruptCallback interruptCallback;
    unsigned char unknown4a0[4];
    unsigned char textHeight;

    void Advance();
    void __cdecl FormatText(COLORREF foreground, COLORREF shadow, int x,
        int font, unsigned int spacing, const char *format, ...);
    void __cdecl FormatRightAlignedText(COLORREF foreground, COLORREF shadow,
        int font, unsigned int spacing, const char *format, ...);
    void __cdecl FormatCenteredText(COLORREF foreground, COLORREF shadow,
        int font, unsigned int spacing, const char *format, ...);
};

struct AnimationManagerView
{
    unsigned char unknown000[0x88d6c0];
    AnimationVmLinkView *active;
    unsigned char unknown88d6c4[4];
    AnimationVmLinkView *secondary;

    AnimationVmView *FindVm(int id);
};

extern AnimationManagerView *g_AnimationManager;
void __stdcall SetAnimationInterrupt(int id, short interrupt);
void __stdcall RunAnimationInterrupt(int id, short interrupt);

typedef char AnimationVmChildrenOffset[(offsetof(AnimationVmView, children) == 0x14) ? 1 : -1];
typedef char AnimationVmChildModeOffset[(offsetof(AnimationVmView, childInterruptMode) == 0x18) ? 1 : -1];
typedef char AnimationVmInterruptOffset[(offsetof(AnimationVmView, pendingInterrupt) == 0x3cc) ? 1 : -1];
typedef char AnimationVmCallbackOffset[(offsetof(AnimationVmView, interruptCallback) == 0x49c) ? 1 : -1];
typedef char AnimationVmSpriteOffset[(offsetof(AnimationVmView, sprite) == 0x3fc) ? 1 : -1];
typedef char AnimationVmFlagsOffset[(offsetof(AnimationVmView, flags) == 0x484) ? 1 : -1];
typedef char AnimationVmFlags2Offset[(offsetof(AnimationVmView, flags2) == 0x488) ? 1 : -1];
typedef char AnimationVmTextHeightOffset[(offsetof(AnimationVmView, textHeight) == 0x4a4) ? 1 : -1];
typedef char AnimationManagerActiveOffset[(offsetof(AnimationManagerView, active) == 0x88d6c0) ? 1 : -1];
typedef char AnimationManagerSecondaryOffset[(offsetof(AnimationManagerView, secondary) == 0x88d6c8) ? 1 : -1];
