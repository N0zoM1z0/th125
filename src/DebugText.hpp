#pragma once
#include "CameraVector.hpp"
#include "StageTimer.hpp"
#include <stddef.h>

struct DebugTextId
{
    unsigned int value;
    DebugTextId() {}
    DebugTextId(unsigned int initial) : value(initial) {}
};

struct DebugTextEntryView
{
    char text[256];
    unsigned int id;
    CameraVector position;
    unsigned int color, shadow, unknown118;
    float unknown11c, unknown120;
    unsigned int unknown124, unknown128, flags, unknown130, unknown134;
    unsigned int unknown138, unknown13c, unknown140, unknown144;
    unsigned int unknown148, unknown14c;
    StageTimerView time;
};

// Observed queue storage and copied defaults; complete manager ownership is open.
struct DebugTextManagerView
{
    unsigned char unknown000[0x98c];
    DebugTextEntryView entries[320];
    unsigned char unknown1c68c[0x164];
    int count;
    unsigned int color, unknown1c7f8, unknown1c7fc;
    float unknown1c800, unknown1c804;
    unsigned int unknown1c808, unknown1c80c, unknown1c810;
    unsigned int unknown1c814, unknown1c818, unknown1c81c, unknown1c820;
    unsigned int unknown1c824, unknown1c828, unknown1c82c, nextId;

    DebugTextId Add(const CameraVector *position, const char *text);
    DebugTextId __cdecl Print(const CameraVector *position, const char *format, ...);
    DebugTextId __cdecl PrintStyled(const CameraVector *position, const char *format, ...);
};
extern DebugTextManagerView *g_DebugTextManager;
typedef char DebugTextEntrySize[(sizeof(DebugTextEntryView) == 0x164) ? 1 : -1];
typedef char DebugTextCountOffset[(offsetof(DebugTextManagerView, count) == 0x1c7f0) ? 1 : -1];
