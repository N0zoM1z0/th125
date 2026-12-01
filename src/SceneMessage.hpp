#pragma once
#include "CallbackTask.hpp"
#include "StageTimer.hpp"

struct SceneMessageView
{
    unsigned int flags, unknown004;
    CallbackTaskView *tickTask, *drawTask;
    int kind, unknown014, value18, duration, value0, value1, state, unknown02c;
    StageTimerView time;

    SceneMessageView() { time.flags &= ~1u; }
    ~SceneMessageView();
};

void __stdcall InitializeSceneMessage(SceneMessageView *message, int kind,
    int duration, int value0, int value1, int drawPriority);
SceneMessageView *__stdcall StartSceneMessage(int kind, int duration,
    int value0, int value1, int drawPriority);

typedef char SceneMessageSize[(sizeof(SceneMessageView) == 0x44) ? 1 : -1];
typedef char SceneMessageTimerOffset[(offsetof(SceneMessageView, time) == 0x30) ? 1 : -1];
