#include "NumericPopupOwnership.hpp"

int UpdateNumericPopups(NumericPopupOwner *owner)
{
    for (int i = 0; i < 13; ++i)
    {
        NumericPopupEntry &popup = owner->entries[i];
        if (!popup.active) continue;
        popup.position.y -= g_AnimationTimeScale * 0.5;
        StageTimerView &time = popup.time;
        int previous = time.current;
        time.previous = previous;
        if (*time.scale > static_cast<double>(0.99f) && *time.scale < 1.01f)
        {
            time.current = static_cast<int>(static_cast<unsigned int>(previous) + 1);
            time.fraction = static_cast<float>(time.fraction + 1.0);
        }
        else
        {
            time.fraction += *time.scale;
            time.current = static_cast<int>(time.fraction);
        }
        if (time.current > 60)
            popup.active = 0;
    }
    return 1;
}

int __fastcall NumericPopupTickCallback(void *context)
{
    return UpdateNumericPopups(static_cast<NumericPopupOwner *>(context));
}

int __stdcall DrawNumericPopups(NumericPopupOwner *owner);
int __fastcall NumericPopupDrawCallback(void *context)
{
    return DrawNumericPopups(static_cast<NumericPopupOwner *>(context));
}
