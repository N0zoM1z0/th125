#include "BgmTrackSelect.hpp"

// The retail diagnostic function at 0x453840 does not inspect its arguments.
void __cdecl TraceAudioCommand(const char *, ...) {}
