#pragma once
#include <stddef.h>

struct MainMenuSavedInputView
{
    unsigned int current, previous, repeated, pressed, released, unknown014, held;
};

struct MainMenuInputView
{
    unsigned int current, previous, repeated, pressed, unknown010;
    unsigned char unknown014[0x94 - 0x14];
    unsigned int heldFrames[32];
    unsigned char unknown114[0x194 - 0x114];
    unsigned int cachedHeldFrames[32], unknown214;
    MainMenuSavedInputView saved;
};

extern MainMenuInputView g_MainMenuInput;
void __stdcall AdvanceMainMenuInput(MainMenuInputView *input);

typedef char MainMenuInputHeldOffset[(offsetof(MainMenuInputView, heldFrames) == 0x94) ? 1 : -1];
typedef char MainMenuInputCacheOffset[(offsetof(MainMenuInputView, cachedHeldFrames) == 0x194) ? 1 : -1];
typedef char MainMenuInputSavedOffset[(offsetof(MainMenuInputView, saved) == 0x218) ? 1 : -1];
typedef char MainMenuInputSize[(sizeof(MainMenuInputView) == 0x234) ? 1 : -1];
