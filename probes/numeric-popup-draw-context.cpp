#include "NumericPopupOwnership.hpp"
#include "AnimationQuadDraw.hpp"

int __stdcall DrawNumericPopups(NumericPopupOwner *owner);
extern "C" int __stdcall NumericPopupDrawProbe(NumericPopupOwner *owner, int mode, int operation)
{
    if (operation == 0) return DrawNumericPopups(owner);
    if (operation == 1) return NumericPopupDrawCallback(owner);
    return DrawDebugTextVm(g_AnimationManager, &owner->vm, mode);
}
