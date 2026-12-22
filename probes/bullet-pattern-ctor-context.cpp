// Diagnostic only: an ordinary COFF reference to the pattern constructor keeps
// its thiscall entry while link-time code generation still sees its body, as
// the native call at 0x409771 requires.
#include "BulletTransform.hpp"

void __stdcall BulletPatternSink(BulletSpawnPattern *pattern);

extern "C" void __stdcall BulletPatternCtorProbe()
{
    BulletSpawnPattern pattern;
    BulletPatternSink(&pattern);
}
