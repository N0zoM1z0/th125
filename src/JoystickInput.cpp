#include "JoystickInput.hpp"
#include <MMSystem.h>
#include <string.h>

extern const char g_InputAcquireMessage[] = "error : DIERR_INPUTLOST %d\r\n";

namespace
{
const HRESULT kInputLost = static_cast<HRESULT>(0x8007001e);
}

// TH125 gameplay polling preserves the previously collected keyboard mask.
// The backend failure paths keep that mask; successful reads merge five
// configurable buttons and four strict axis-threshold comparisons.
unsigned int __fastcall MergeJoystickInput(unsigned int buttons)
{
    const JoystickConfigurationView &configuration =
        *reinterpret_cast<const JoystickConfigurationView *>(&g_MainRuntime);
    JOYINFOEX info;
    JoystickState2View state;
    if ((g_MainRuntime.flags & 0x800) == 0)
    {
        memset(&info, 0, sizeof(info));
        info.dwSize = sizeof(info);
        info.dwFlags = 0xff;
        if (joyGetPosEx(0, &info) != 0)
            return buttons;
        {
            if (g_JoystickBindings.fire >= 0)
                buttons |= (info.dwButtons & (1u << g_JoystickBindings.fire)) ? 1 : 0;
            if (g_JoystickBindings.bomb >= 0)
                buttons |= (info.dwButtons & (1u << g_JoystickBindings.bomb)) ? 2 : 0;
            if (g_JoystickBindings.pause >= 0)
                buttons |= (info.dwButtons & (1u << g_JoystickBindings.pause)) ? 0x10000000 : 0;
            if (g_JoystickBindings.slow >= 0)
                buttons |= (info.dwButtons & (1u << g_JoystickBindings.slow)) ? 4 : 0;
            if (g_JoystickBindings.skip >= 0)
                buttons |= (info.dwButtons & (1u << g_JoystickBindings.skip)) ? 0x80 : 0;
            unsigned int maximum = g_JoystickCapabilities.wXmax;
            unsigned int minimum = g_JoystickCapabilities.wXmin;
            unsigned int band = (maximum - minimum) >> 2;
            unsigned int center = (maximum + minimum) >> 1;
            unsigned int position = info.dwXpos;
            buttons |= (position > center + band ? 0x40u : 0) |
                (position < center - band ? 0x20u : 0);
            minimum = g_JoystickCapabilities.wYmin;
            maximum = g_JoystickCapabilities.wYmax;
            band = (maximum - minimum) >> 2;
            center = (maximum + minimum) >> 1;
            position = info.dwYpos;
            return buttons | (position > center + band ? 0x10u : 0) |
                (position < center - band ? 8u : 0);
        }
    }

    if (FAILED(g_JoystickDevice->vtable->Poll(g_JoystickDevice)))
    {
        int attempts = 0;
        HRESULT result = g_JoystickDevice->vtable->Acquire(g_JoystickDevice);
        while (result == kInputLost)
        {
            result = g_JoystickDevice->vtable->Acquire(g_JoystickDevice);
            InputAcquireHook(g_InputAcquireMessage, attempts);
            if (++attempts >= 400)
                return buttons;
        }
        return buttons;
    }

    memset(&state, 0, sizeof(state));
    if (FAILED(g_JoystickDevice->vtable->GetDeviceState(g_JoystickDevice, sizeof(state), &state)))
        return buttons;
    {
        if (g_JoystickBindings.fire >= 0)
            buttons |= state.buttons[g_JoystickBindings.fire] >> 7;
        if (g_JoystickBindings.bomb >= 0)
            buttons |= (state.buttons[g_JoystickBindings.bomb] >> 6) & 2;
        if (g_JoystickBindings.pause >= 0)
            buttons |= (state.buttons[g_JoystickBindings.pause] & 0x80) << 21;
        if (g_JoystickBindings.slow >= 0)
            buttons |= (state.buttons[g_JoystickBindings.slow] >> 5) & 4;
        if (g_JoystickBindings.skip >= 0)
            buttons |= state.buttons[g_JoystickBindings.skip] & 0x80;
        // The native positive-Y test reads X, not Y.
        return (state.x < -static_cast<int>(configuration.thresholdX) ? 0x20u : 0) |
            (state.y < -static_cast<int>(configuration.thresholdY) ? 8u : 0) |
            (state.x > configuration.thresholdX ? 0x40u : 0) |
            (state.x > configuration.thresholdY ? 0x10u : 0) | buttons;
    }
}
