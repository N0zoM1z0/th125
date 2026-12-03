// Compile-only normal and fallback sprite selections from the animation interpreter.
#include "AnimationSpriteSelect.hpp"
#include "AnimationCreation.hpp"

extern "C" int __stdcall SpriteSelectionProbe(CreatedAnimationVmView *vm, int index,
    AnimationDocumentView *fallback)
{
    return index >= 0 ? SelectPlayerCameraSprite(vm, vm->document, index)
        : SelectPlayerCameraSprite(vm, fallback, 297);
}
