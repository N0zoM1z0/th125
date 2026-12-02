#include "SoundTest.hpp"
extern "C" int __stdcall SoundTestProbe(SoundTestView *self)
{
    return DrawSoundTest(self);
}
