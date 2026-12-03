#include "AnimationTextureClear.hpp"

// The shared and local document clears in the scene-list path at 0x441D7B.
extern "C" void __stdcall AnimationTextureClearProbe(AnimationDocumentView *shared,
    AnimationDocumentView *local)
{
    ClearAnimationTexture(&shared->textures[0]);
    ClearAnimationTexture(&local->textures[1]);
    ClearAnimationTexture(&local->textures[2]);
    ClearAnimationTexture(&local->textures[3]);
}
