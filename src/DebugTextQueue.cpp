#include "DebugTextLifecycle.hpp"

namespace
{
struct DebugTextPauseView
{
    unsigned int unknown000;
    int paused;
};
}
extern DebugTextPauseView *g_DebugTextPauseOwner;

// Age live strings, update their optional alternating colors and compact
// the surviving records in their original order.
void __stdcall UpdateDebugTextQueue(DebugTextManagerView *self)
{
    int kept = 0;
    DebugTextEntryView *destination = self->entries;
    for (int index = 0; index < self->count; ++index)
    {
        DebugTextEntryView *entry = &self->entries[index];
        unsigned int pauseSensitive = entry->unknown14c;
        DebugTextPauseView *pause = g_DebugTextPauseOwner;
        if (!pauseSensitive || !pause || !pause->paused)
        {
            if (static_cast<int>(entry->unknown138) < 1000000)
                --entry->unknown138;
        }
        if (static_cast<int>(entry->unknown138) < 0)
            continue;

        int period = static_cast<int>(entry->unknown144);
        if (period > 0)
            entry->color = entry->time.current % (period * 2) < period ?
                entry->shadow : entry->unknown118;

        pause = g_DebugTextPauseOwner;
        if (!pauseSensitive || !pause || !pause->paused)
        {
            StageTimerView &time = entry->time;
            int previous = time.current;
            time.previous = previous;
            if (*time.scale > static_cast<double>(0.99f) && *time.scale < 1.01f)
            {
                ++previous;
                time.current = previous;
                time.fraction = static_cast<float>(time.fraction + 1.0);
            }
            else
            {
                time.fraction = *time.scale + time.fraction;
                time.current = static_cast<int>(time.fraction);
            }
        }
        if (kept != index)
        {
            *destination = *entry;
            entry->id = 0;
        }
        ++kept;
        ++destination;
    }
    self->count = kept;
}
