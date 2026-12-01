#include "SceneMessageCallbacks.hpp"
#include "SceneMessage.hpp"
#include "SceneLifecycle.hpp"
#include "MainRuntime.hpp"
#include "Random.hpp"
#include "StageTween.hpp"

struct SceneShakeRuntimeView
{
    unsigned char unknown000[0x51c];
    float x, y;
};

int __fastcall TickSceneMessageBase(void *context)
{
    SceneMessageView *message = static_cast<SceneMessageView *>(context);
    if (g_MessageAbortRequested) return 7;
    int duration = message->duration;
    if (duration)
    {
        message->value18 = static_cast<int>(255.0 - message->time.fraction * 255.0 / duration);
        if (message->value18 < 0) message->value18 = 0;
    }
    if (message->time.current >= duration) return 7;
    AdvanceStageTimer(&message->time);
    return 1;
}

int __fastcall TickSceneMessage2(void *context)
{
    SceneMessageView *message = static_cast<SceneMessageView *>(context);
    if (g_MessageAbortRequested) return 7;
    int duration = message->duration;
    if (duration)
    {
        if (message->time.current < duration)
            message->value18 = static_cast<int>(message->time.fraction * 255.0 / duration);
        else message->value18 = 255;
        if (message->value18 < 0) message->value18 = 0;
    }
    if (message->time.current >= static_cast<int>(static_cast<unsigned int>(duration) + 2)) return 7;
    if (!g_SceneController || !(((g_SceneController->flags >> 2) | g_SceneController->flags) & 1))
        AdvanceStageTimer(&message->time);
    return 1;
}

int __fastcall TickSceneMessage1(void *context)
{
    SceneMessageView *message = static_cast<SceneMessageView *>(context);
    if (g_MessageAbortRequested) return 7;
    AdvanceStageTimer(&message->time);
    if (message->time.current >= message->duration) return 7;
    int difference = static_cast<int>(static_cast<unsigned int>(message->value1) - message->value0);
    float amplitude = difference * message->time.fraction;
    amplitude = amplitude / message->duration;
    amplitude = amplitude + message->value0;
    SceneShakeRuntimeView *shake = reinterpret_cast<SceneShakeRuntimeView *>(&g_MainRuntime);
    switch (NextRandom32(&g_TextRandomState) % 3)
    {
    case 0: shake->x = 0.0f; break;
    case 1: shake->x = amplitude; break;
    case 2: shake->x = -amplitude; break;
    }
    switch (NextRandom32(&g_TextRandomState) % 3)
    {
    case 0: shake->y = 0.0f; break;
    case 1: shake->y = amplitude; break;
    case 2: shake->y = -amplitude; break;
    }
    return 1;
}

int __fastcall TickSceneMessage4(void *context)
{
    SceneMessageView *message = static_cast<SceneMessageView *>(context);
    unsigned int alpha = static_cast<unsigned int>(message->value1) >> 24;
    if (g_MessageAbortRequested) return 7;
    if (message->time.current < message->duration)
    {
        message->value18 = static_cast<int>(alpha - static_cast<unsigned int>(
            message->time.fraction * alpha / message->duration));
        if (message->value18 < 0) message->value18 = 0;
    }
    else
    {
        if (--message->value0 <= 0)
        {
            message->value18 = 0;
            return 7;
        }
        message->value18 = 0;
        SetStageTimer(&message->time, 0);
    }
    AdvanceStageTimer(&message->time);
    return 1;
}

int __fastcall TickSceneMessage6(void *context)
{
    SceneMessageView *message = static_cast<SceneMessageView *>(context);
    if (!message->unknown02c)
    {
        if (message->duration && message->time.current <= message->duration)
        {
            message->value18 = static_cast<int>(message->time.fraction * 128.0 / message->duration);
            AdvanceStageTimer(&message->time);
            return 1;
        }
    }
    else
    {
        if (message->time.current > 8) return 7;
        message->value18 = 128 - static_cast<int>(message->time.fraction * 128.0 * 0.125);
    }
    AdvanceStageTimer(&message->time);
    return 1;
}

int __fastcall TickSceneMessage8(void *context)
{
    SceneMessageView *message = static_cast<SceneMessageView *>(context);
    if (g_MessageAbortRequested) return 7;
    if (!g_SceneController) return 1;
    unsigned int flags = g_SceneController->flags;
    if (((flags >> 2) | flags) & 1) return 1;
    if (flags & 0x72) return 1;
    AdvanceStageTimer(&message->time);
    float progress;
    int sustainEnd = static_cast<int>(static_cast<unsigned int>(message->value0) + message->value1);
    if (message->time.current < message->value0)
        progress = message->time.fraction / message->value0;
    else if (message->time.current < sustainEnd) progress = 1.0f;
    else
    {
        unsigned int end = static_cast<unsigned int>(sustainEnd) + message->state;
        if (message->time.current >= static_cast<int>(end)) return 7;
        float remaining = static_cast<float>(end) - message->time.fraction;
        progress = remaining / static_cast<unsigned int>(message->state);
    }
    float amplitude = message->duration * progress;
    SceneShakeRuntimeView *shake = reinterpret_cast<SceneShakeRuntimeView *>(&g_MainRuntime);
    switch (NextRandom32(&g_TextRandomState) % 3)
    {
    case 0: shake->x = 0.0f; break;
    case 1: shake->x = amplitude; break;
    case 2: shake->x = -amplitude; break;
    }
    switch (NextRandom32(&g_TextRandomState) % 3)
    {
    case 0: shake->y = 0.0f; break;
    case 1: shake->y = amplitude; break;
    case 2: shake->y = -amplitude; break;
    }
    return 1;
}
