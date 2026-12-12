#include "JoystickInput.hpp"

struct InputBindingDefaultsView
{
    unsigned char unknown000[0x234];
    JoystickBindingsView bindings;
    InputBindingDefaultsView *InitializeInputBindingDefaults();
};

InputBindingDefaultsView *InputBindingDefaultsView::InitializeInputBindingDefaults()
{
    bindings.fire = 0;
    bindings.bomb = 2;
    bindings.slow = 1;
    bindings.skip = -1;
    bindings.pause = 2;
    bindings.unknown008[0] = -1;
    bindings.unknown008[1] = -1;
    bindings.unknown008[2] = -1;
    bindings.unknown008[3] = -1;
    return this;
}
