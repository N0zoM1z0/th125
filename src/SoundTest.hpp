#pragma once
#include <stddef.h>

// Fields observed by the draw owner; construction and lifetime remain open.
struct SoundTestView
{
    unsigned char unknown000[0x30];
    int mode, selection;
    unsigned char unknown038[0x10c - 0x38];
    int soundIndex;
};
int __stdcall DrawSoundTest(SoundTestView *self);
typedef char SoundTestIndexOffset[(offsetof(SoundTestView, soundIndex) == 0x10c) ? 1 : -1];
