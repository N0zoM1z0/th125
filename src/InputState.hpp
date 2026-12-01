#pragma once

struct InputStateView
{
    unsigned int current;
    unsigned int previous;
    unsigned int repeat;
    unsigned int pressed;
    unsigned int released;
    unsigned int heldFrames[32];
    unsigned char unknown094[0x80];
    unsigned int heldFrameCopies[32]; // +0x114; written only for held inputs
    unsigned char unknown194[0x98];
    unsigned int held;
};

typedef char InputStateViewSize[(sizeof(InputStateView) == 0x230) ? 1 : -1];

void __fastcall UpdateInputRepeatState(InputStateView *self);
