#include "NumericPopupQueue.hpp"
#include "NumericPopupOwnership.hpp"

void __stdcall QueueEnemyScorePopup(int value, const CameraVector *position)
{
    NumericPopupOwner *owner = g_NumericPopupOwner;
    if (owner->cursor >= 10)
        owner->cursor = 0;
    NumericPopupEntry &entry = owner->entries[owner->cursor];
    entry.active = 1;

    int count = 0;
    if (value >= 0)
    {
        for (; value; value /= 10)
        {
            entry.digits[count] = static_cast<unsigned char>(value % 10);
            ++count;
        }
        if (!count)
        {
            entry.digits[0] = 0;
            count = 1;
        }
    }
    else
    {
        entry.digits[0] = 10;
        count = 1;
    }

    entry.digitCount = static_cast<unsigned char>(count);
    entry.color = 0xffffffff;
    StageTimerView &time = entry.time;
    if (!(time.flags & 1))
    {
        time.fraction = 0.0f;
        time.current = 0;
        time.previous = -999999;
        time.scale = &g_AnimationTimeScale;
        time.flags |= 1;
    }
    time.fraction = 0.0f;
    time.current = 0;
    time.previous = -1;
    entry.position = *position;
    ++owner->cursor;
}
