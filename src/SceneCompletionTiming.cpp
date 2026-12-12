#include "SceneCompletionTiming.hpp"
#include "SceneLifecycle.hpp"
#include "SceneClock.hpp"
#include "GameState.hpp"
#include <math.h>

struct SceneCompletionRecord
{
    unsigned char unknown000[0x4c];
    int codes[1];
};

// Only the two independently observed table projections are used.
struct SceneCompletionRecordTables
{
    unsigned char unknown000[0x20];
    SceneCompletionRecord *live[566];
    struct ReplayEntry
    {
        SceneCompletionRecord *record;
        unsigned char unknown004[0x20];
    } replay[1];
};
typedef char CompletionReplayOffset[(offsetof(SceneCompletionRecordTables, replay) == 0x8f8) ? 1 : -1];

extern SceneCompletionRecordTables *g_SceneCompletionRecords;

namespace
{
__forceinline int CompletionCode(int seconds, int hundredths)
{
    unsigned int value = (static_cast<unsigned int>(hundredths) +
        static_cast<unsigned int>(seconds) + 22u) * 1000u;
    value += static_cast<unsigned int>((seconds + 66) % 1000);
    value *= 100u;
    return static_cast<int>(value + static_cast<unsigned int>((hundredths + 33) % 100));
}
}

// Sample elapsed wall time, quantize to the original 0.0167-second
// intervals, and settle the current live or replay record.
void SettleSceneCompletionTiming()
{
    SceneCompletionTimingView *stage = g_SceneCompletionTiming;
    const unsigned int flags = stage->flags;
    if (flags & 1u)
    {
        if (!(flags & 0x40u))
        {
            stage->clockStarted = ReadSceneClock();
            stage->flags |= 0x40u;
        }
        return;
    }
    if (!(flags & 0x40u)) return;

    stage->frameCountAtFinish = stage->activeFrames;
    const double elapsed = ReadSceneClock() - stage->clockStarted;
    stage->roundedElapsed = elapsed;
    const double residue = fmod(elapsed, 0.0167);
    stage->roundedElapsed = elapsed - residue;
    if (residue >= 0.00835)
        stage->roundedElapsed += 0.0167;

    const double whole = floor(stage->roundedElapsed);
    int seconds = static_cast<int>(whole);
    if (seconds >= 1000) seconds = 999;
    const int hundredths = static_cast<int>((stage->roundedElapsed - whole) * 100.0);
    stage->roundedElapsed = 0.0;
    stage->flags &= ~0x40u;
    stage->recordCode = CompletionCode(seconds, hundredths);
    const int slot = stage->recordIndex;
    if (g_SceneController->mode74 == 0)
        g_SceneCompletionRecords->live[g_GameState.currentSceneIndex]->codes[slot] = stage->recordCode;
    else
    {
        stage->recordCode = g_SceneCompletionRecords->replay[g_GameState.currentSceneIndex].record->codes[slot];
        if (CheckSceneCompletionCode(stage))
            SetSceneCompletionCode(stage, 999, 99);
    }
    ++stage->recordIndex;
}
