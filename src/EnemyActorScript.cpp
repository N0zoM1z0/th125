#include "PhotoEnemyState.hpp"
#include "GameState.hpp"
#include "PlayerLifecycle.hpp"
#include <stdlib.h>

namespace EnemyPhoto
{
int __stdcall StepEnemyScript(SecondaryVm *context, float frames);

struct EnemyScriptNode
{
    SecondaryVm *context;
    EnemyScriptNode *next, *previous;
};
typedef char EnemyScriptHeadLayout[(offsetof(PhotoEnemy, scriptBase) == 0x11b0 &&
    sizeof(EnemyScriptNode) == 0xc) ? 1 : -1];

int __stdcall RunEnemyScriptContexts(PhotoEnemy *actor, float frames)
{
    int root = 1;
    EnemyScriptNode *node = reinterpret_cast<EnemyScriptNode *>(&actor->scriptBase);
    while (node)
    {
        SecondaryVm *context = node->context;
        EnemyScriptNode *next = node->next;
        actor->current = context;
        int result = StepEnemyScript(context, frames);
        if (root)
        {
            if (result) return -1;
            root = 0;
        }
        else if (result)
        {
            free(actor->current);
            if (node->next) node->next->previous = node->previous;
            if (node->previous) node->previous->next = node->next;
            node->next = 0;
            node->previous = 0;
            free(node);
        }
        node = next;
    }
    actor->current = &actor->root;
    return 0;
}

struct EnemyInterrupt
{
    int shotLimit, timeLimit;
    const char *shotScript, *timeScript;
};
struct EnemyInterruptView
{
    unsigned char unknown000[0x142c];
    StageTimerView scriptTime, localTime;
    unsigned char unknown1454[0x393c - 0x1454];
    int shotLimit, unknown3940, shotsRemaining, unknown3948, activeShotLimit;
    unsigned char unknown3950[0x39d8 - 0x3950];
    EnemyInterrupt interrupts[8];
};
typedef char EnemyInterruptLayout[(offsetof(EnemyInterruptView, localTime) == 0x1440 &&
    offsetof(EnemyInterruptView, shotsRemaining) == 0x3944 &&
    offsetof(EnemyInterruptView, interrupts) == 0x39d8 && sizeof(EnemyInterrupt) == 0x10) ? 1 : -1];

static __forceinline void InitializeInterruptTimer(StageTimerView &clock)
{
    if (!(clock.flags & 1))
    {
        clock.fraction = 0.0f;
        clock.current = 0;
        clock.previous = -999999;
        clock.scale = &g_AnimationTimeScale;
        clock.flags |= 1;
    }
}

struct EnemyInterruptPlayerView
{
    unsigned char unknown000[0x3834];
    int shotIndex;
};

const char *__stdcall SelectEnemyInterrupt(PhotoEnemy *actor)
{
    EnemyInterruptView &state = reinterpret_cast<EnemyInterruptView &>(*actor);
    state.shotsRemaining = state.shotLimit;
    state.activeShotLimit = 0;
    for (unsigned int slot = 0; slot < 8; ++slot)
    {
        if (state.interrupts[slot].shotLimit < 0) continue;
        int &limit = state.interrupts[slot].shotLimit;
        state.shotsRemaining -= limit;
        state.activeShotLimit = limit;
        const int shots = reinterpret_cast<EnemyInterruptPlayerView *>(g_PlayerSystem)->shotIndex;
        if (shots < limit) break;
        const char *script = state.interrupts[slot].shotScript;
        limit = -1;
        return script;
    }
    for (unsigned int slot = 0; slot < 8; ++slot)
    {
        if (state.interrupts[slot].timeLimit < 0) continue;
        if (state.scriptTime.current < state.interrupts[slot].timeLimit) break;
        state.interrupts[slot].timeLimit = -1;
        InitializeInterruptTimer(state.scriptTime);
        state.scriptTime.current = 0;
        state.scriptTime.fraction = 0.0f;
        state.scriptTime.previous = -1;
        actor->flags |= 0x1000000;
        return state.interrupts[slot].timeScript;
    }
    const int escapeFrame = 1000000;
    if (!(actor->flags & 0x800000) || state.localTime.current >= escapeFrame || g_GameState.time.current >= 60)
        return 0;
    InitializeInterruptTimer(state.localTime);
    state.localTime.current = escapeFrame;
    state.localTime.fraction = static_cast<float>(escapeFrame);
    state.localTime.previous = escapeFrame - 1;
    actor->flags |= 0x1000000;
    for (unsigned int slot = 0; slot < 8; ++slot)
    {
        state.interrupts[slot].shotLimit = -1;
        state.interrupts[slot].timeLimit = -1;
    }
    return "BossEscape";
}
}
