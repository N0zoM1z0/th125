#include "MainMenuInput.hpp"

extern "C" void __stdcall MainMenuInputProbe(MainMenuInputView *input)
{
    AdvanceMainMenuInput(input);
}
