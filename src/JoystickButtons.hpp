#pragma once

extern unsigned char g_JoystickButtonState[128];
unsigned char *PollJoystickButtons();

#include "InputBackend.hpp"
extern DirectInputDeviceView *g_JoystickDevice;
