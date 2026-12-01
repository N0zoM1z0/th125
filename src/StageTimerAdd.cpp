#include "StageTimerAdd.hpp"

int __stdcall AddStageTimer(StageTimerView *timer, float frames)
{
    timer->previous = timer->current;
    if (*timer->scale > static_cast<double>(0.99f) && *timer->scale < 1.01f)
    {
        timer->fraction += frames;
        timer->current = static_cast<int>(timer->fraction);
        return timer->current;
    }
    frames = *timer->scale * frames;
    timer->fraction = frames + timer->fraction;
    timer->current = static_cast<int>(timer->fraction);
    return timer->current;
}
