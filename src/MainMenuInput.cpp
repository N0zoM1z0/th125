#include "MainMenuInput.hpp"

void __stdcall AdvanceMainMenuInput(MainMenuInputView *input)
{
    unsigned int buttons = input->saved.current, mask = 1;
    input->saved.repeated = 0;
    input->saved.held = 0;
    for (int i = 0; i < 32; )
    {
        if (buttons & 1)
        {
            ++input->heldFrames[i];
            if (input->heldFrames[i] >= 8) input->saved.held |= mask;
            if (input->heldFrames[i] >= 26)
            {
                input->saved.repeated |= mask;
                input->heldFrames[i] -= 8;
            }
            input->cachedHeldFrames[i] = input->heldFrames[i];
        }
        else input->heldFrames[i] = 0;
        ++i;
        buttons >>= 1;
        mask += mask;
    }
    unsigned int current = input->saved.current;
    unsigned int changed = input->saved.previous ^ current;
    input->saved.pressed = changed & current;
    input->saved.released = ~current & changed;
}
