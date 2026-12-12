#pragma once
#include <stddef.h>

#pragma pack(push, 4)
struct SceneCompletionTimingView
{
    unsigned char unknown000[0x3c];
    unsigned int flags;
    unsigned char unknown040[0xc];
    int recordIndex;
    int activeFrames, frameCountAtFinish;
    double clockStarted, roundedElapsed;
    int recordCode;
};
#pragma pack(pop)

typedef char CompletionClockOffset[(offsetof(SceneCompletionTimingView, clockStarted) == 0x58) ? 1 : -1];
typedef char CompletionCodeOffset[(offsetof(SceneCompletionTimingView, recordCode) == 0x68) ? 1 : -1];

extern SceneCompletionTimingView *g_SceneCompletionTiming;
int __stdcall CheckSceneCompletionCode(const SceneCompletionTimingView *self);
void __stdcall SetSceneCompletionCode(SceneCompletionTimingView *self, int seconds, int hundredths);
void SettleSceneCompletionTiming();
