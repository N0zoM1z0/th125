#include "SceneCompletionTiming.hpp"
#include "SceneLifecycle.hpp"
#include "SceneClock.hpp"
#include "GameState.hpp"
#include <math.h>

struct SceneCompletionRecord
{
    __forceinline int &Code(int slot)
    {
        return reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(this) + 0x4c)[slot];
    }
};

// These are accessors for observed tables, not a claim about the complete
// allocation or the total number of entries.
struct SceneCompletionRecordTables
{
    __forceinline SceneCompletionRecord *LiveRecord(int scene)
    {
        return reinterpret_cast<SceneCompletionRecord **>(
            reinterpret_cast<unsigned char *>(this) + 0x20)[scene];
    }

    struct ReplayEntry
    {
        SceneCompletionRecord *record;
        unsigned char unknown004[0x20];
    };

    __forceinline SceneCompletionRecord *ReplayRecord(int scene)
    {
        return reinterpret_cast<ReplayEntry *>(
            reinterpret_cast<unsigned char *>(this) + 0x8f8)[scene].record;
    }
};
typedef char CompletionReplayStride[(sizeof(SceneCompletionRecordTables::ReplayEntry) == 0x24) ? 1 : -1];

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
        g_SceneCompletionRecords->LiveRecord(g_GameState.currentSceneIndex)->Code(slot) = stage->recordCode;
    else
    {
        stage->recordCode = g_SceneCompletionRecords->ReplayRecord(g_GameState.currentSceneIndex)->Code(slot);
        if (CheckSceneCompletionCode(stage))
            SetSceneCompletionCode(stage, 999, 99);
    }
    ++stage->recordIndex;
}
