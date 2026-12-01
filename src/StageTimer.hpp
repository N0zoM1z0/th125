#pragma once

// TH125 timer: previous +0, current +4, fraction +8, scale +0xC, flags +0x10.
struct StageTimerView
{
    int previous, current;
    float fraction;
    float *scale;
    unsigned int flags;
};
typedef char StageTimerSize[(sizeof(StageTimerView) == 0x14) ? 1 : -1];
extern float g_AnimationTimeScale;
