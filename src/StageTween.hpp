#pragma once
#include "StageTimer.hpp"
#include "CameraVector.hpp"
struct StageVectorTween
{
    CameraVector initial, target, control1, control2;
    StageTimerView time;
    int duration, mode;
};
struct StageFogView
{
    float start, end;
    float channels[4];
    unsigned int packed;
    void Pack();
    StageFogView operator+(const StageFogView &other) const;
    StageFogView operator-(const StageFogView &other) const;
    StageFogView operator*(float scale) const;
};
struct StageFogTween
{
    StageFogView initial, target, control1, control2;
    StageTimerView time;
    int duration, mode;
};
typedef char VectorTweenSize[(sizeof(StageVectorTween)==0x4c)?1:-1];
typedef char FogViewSize[(sizeof(StageFogView)==0x1c)?1:-1];
typedef char FogTweenSize[(sizeof(StageFogTween)==0x8c)?1:-1];
int __stdcall AdvanceStageTimer(StageTimerView *self);
void __stdcall SetStageTimer(StageTimerView *self, int frame);
CameraVector __stdcall StepStageVectorTween(StageVectorTween *self);
StageFogView __stdcall StepStageFogTween(StageFogTween *self);
float __stdcall StageVectorTweenFactor(StageVectorTween *self);
float __stdcall StageFogTweenFactor(StageFogTween *self);
float __stdcall EvaluateStageEasing(int curve, float progress);
