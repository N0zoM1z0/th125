#include "AnimationRuntime.hpp"

extern AnimationVmView *volatile g_AnimationScriptProbeVm;

extern "C" void __stdcall AnimationScriptExecuteProbe()
{
    g_AnimationScriptProbeVm->Advance();
}
