#include "MainMenuInput.hpp"

// A released shutter button reports the sentinel instead of a held duration.
unsigned int PlayerCameraInputDirection()
{
    return (g_MainMenuInput.saved.current & 1) ? g_MainMenuInput.heldFrames[0] : 999;
}
