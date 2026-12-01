#include "SceneInput.hpp"
#include "MainMenuInput.hpp"

void ResetSceneInput()
{
    g_MainMenuInput.saved.repeated = 0;
    g_MainMenuInput.saved.held = 0;
    for (unsigned int i = 0; i < 32; ++i)
    {
        g_MainMenuInput.heldFrames[i] = 0;
        g_MainMenuInput.cachedHeldFrames[i] = 0;
    }
    g_MainMenuInput.saved.pressed = 0;
    g_MainMenuInput.saved.released = 0;
}
