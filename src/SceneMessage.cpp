#include "SceneMessage.hpp"
#include "CallbackTaskCreation.hpp"
#include <string.h>

int __fastcall TickSceneMessageBase(void *message);
int __fastcall TickSceneMessage1(void *message);
int __fastcall TickSceneMessage2(void *message);
int __fastcall TickSceneMessage4(void *message);
int __fastcall TickSceneMessage6(void *message);
int __fastcall TickSceneMessage8(void *message);
int __fastcall DrawSceneMessageBase(void *message);
int __fastcall DrawSceneMessage2(void *message);
int __fastcall DrawSceneMessage4(void *message);
int __fastcall DrawSceneMessage6(void *message);
int __fastcall DrawSceneMessage7(void *message);
int __fastcall RemoveSceneMessage(void *message);

void __stdcall InitializeSceneMessage(SceneMessageView *message, int kind,
    int duration, int value0, int value1, int drawPriority)
{
    switch (kind)
    {
    case 0:
        message->tickTask = CreateActiveTickTask(TickSceneMessageBase, message, 15);
        message->drawTask = CreateActiveDrawTask(DrawSceneMessageBase, message, drawPriority);
        break;
    case 1:
        message->tickTask = CreateActiveTickTask(TickSceneMessage1, message, 15);
        break;
    case 2:
        message->tickTask = CreateActiveTickTask(TickSceneMessage2, message, 15);
        message->drawTask = CreateActiveDrawTask(DrawSceneMessage2, message, drawPriority);
        break;
    case 3:
        message->value18 = 255;
        message->tickTask = CreateActiveTickTask(TickSceneMessageBase, message, 15);
        message->drawTask = CreateActiveDrawTask(DrawSceneMessage2, message, drawPriority);
        break;
    case 4:
        message->tickTask = CreateActiveTickTask(TickSceneMessage4, message, 15);
        message->drawTask = CreateActiveDrawTask(DrawSceneMessage4, message, drawPriority);
        break;
    case 5:
        message->tickTask = CreateActiveTickTask(TickSceneMessage2, message, 15);
        message->drawTask = CreateActiveDrawTask(DrawSceneMessageBase, message, drawPriority);
        break;
    case 6:
        message->tickTask = CreateActiveTickTask(TickSceneMessage6, message, 15);
        message->drawTask = CreateActiveDrawTask(DrawSceneMessage6, message, drawPriority);
        break;
    case 7:
        message->tickTask = CreateActiveTickTask(TickSceneMessage6, message, 15);
        message->drawTask = CreateActiveDrawTask(DrawSceneMessage7, message, drawPriority);
        break;
    case 8:
        message->tickTask = CreateActiveTickTask(TickSceneMessage8, message, 15);
        break;
    }
    message->tickTask->remove = RemoveSceneMessage;
    if (!(message->time.flags & 1))
    {
        message->time.fraction = 0.0f;
        message->time.current = 0;
        message->time.previous = -999999;
        message->time.scale = &g_AnimationTimeScale;
        message->time.flags |= 1;
    }
    message->time.fraction = 0.0f;
    message->time.current = 0;
    message->time.previous = -1;
    message->kind = kind;
    message->state = 0;
    message->duration = duration;
    message->value0 = value0;
    message->value1 = value1;
}

SceneMessageView *__stdcall StartSceneMessage(int kind, int duration,
    int value0, int value1, int drawPriority)
{
    SceneMessageView *message = new SceneMessageView;
    if (message)
    {
        memset(message, 0, sizeof(*message));
        message->flags |= 2;
        InitializeSceneMessage(message, kind, duration, value0, value1, drawPriority);
    }
    return message;
}
