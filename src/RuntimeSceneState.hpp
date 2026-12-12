#pragma once
#include "MainRuntime.hpp"

struct RuntimeFrontView;
struct RuntimeSceneStateView
{
    unsigned char unknown000[0x554];
    int current, next, previous, unknown560, restarting;
    unsigned char unknown568[0x800 - 0x568];
    int pendingWorker, unknown804, unknown808, frameResult;
    unsigned char unknown810[0x9a8 - 0x810];
    RuntimeFrontView *front;
    unsigned char unknown9ac[0x9c0 - 0x9ac];
    unsigned int clearColor;
};

struct RuntimeResizeStateView
{
    unsigned int enabled : 1;
    unsigned int pending : 1;
    unsigned int cycle : 2;
    unsigned int : 28;
    int delay;
};

inline RuntimeSceneStateView &RuntimeSceneState(MainRuntimeView *self)
{
    return *reinterpret_cast<RuntimeSceneStateView *>(self);
}

inline RuntimeResizeStateView &RuntimeResizeState(MainRuntimeView *self)
{
    return *reinterpret_cast<RuntimeResizeStateView *>(
        reinterpret_cast<unsigned char *>(self) + 0x2b40);
}

typedef char RuntimeSceneFrameResultOffset[(offsetof(RuntimeSceneStateView, frameResult) == 0x80c) ? 1 : -1];
typedef char RuntimeSceneClearColorOffset[(offsetof(RuntimeSceneStateView, clearColor) == 0x9c0) ? 1 : -1];
typedef char RuntimeResizeDelayOffset[(offsetof(RuntimeResizeStateView, delay) == 4) ? 1 : -1];
