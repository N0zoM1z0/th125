#include "JoystickInput.hpp"
#include "ErrorLog.hpp"

extern const char g_JoystickUnavailableMessage[] =
    "\x8e\x67\x82\xa6\x82\xe9\x83\x70\x83\x62\x83\x68\x82\xaa\x91\xb6\x8d\xdd"
    "\x82\xb5\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc5\x82\xb7\x81\x41\x8e\x63\x94\x4f\r\n";

int __cdecl InitializeWinmmJoystickCapabilities()
{
    JOYINFOEX info;
    info.dwSize = sizeof(info);
    info.dwFlags = 0xff;
    if (joyGetPosEx(0, &info) != 0 && joyGetPosEx(1, &info) != 0)
    {
        AppendLog(&g_RuntimeLog.buffer, g_JoystickUnavailableMessage);
        return 1;
    }
    // Native always queries device zero, even after the slot-one fallback.
    joyGetDevCapsA(0, &g_JoystickCapabilities, sizeof(g_JoystickCapabilities));
    return 0;
}
