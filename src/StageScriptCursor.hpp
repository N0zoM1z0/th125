#pragma once
#include "StageScript.hpp"

struct StageScriptInstruction
{
    int frame;
    short opcode, byteSize;
    int firstArgument;
};

// Script execution fields in StageScriptView. The older allocation view's
// initialFrame/currentFrame slots are actually instruction pointers.
struct StageScriptCursorView
{
    unsigned char unknown000[0x1c];
    StageScriptInstruction *scriptStart;
    unsigned char unknown020[0x18];
    StageTimerView scriptTime;
    StageScriptInstruction *instruction;
};

inline StageScriptCursorView *StageScriptCursor(StageScriptView *stage)
{
    return reinterpret_cast<StageScriptCursorView *>(stage);
}

void __fastcall SeekStageScriptMarker(void *unused, int marker);

typedef char StageScriptStartOffset[(offsetof(StageScriptCursorView, scriptStart) == 0x1c) ? 1 : -1];
typedef char StageScriptTimeOffset[(offsetof(StageScriptCursorView, scriptTime) == 0x38) ? 1 : -1];
typedef char StageScriptCursorOffset[(offsetof(StageScriptCursorView, instruction) == 0x4c) ? 1 : -1];
