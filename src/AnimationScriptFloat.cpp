#include "AnimationScriptFloat.hpp"
#include "AnimationScriptRandom.hpp"
#include "RuntimeCamera.hpp"

extern TextRandomStateView g_AnimationRandomState;

float __stdcall ReadAnimationScriptFloat(AnimationScriptVmOperands *vm, float value)
{
    // Round the RNG results through the float operand slot before returning in ST(0).
    volatile float &narrowedRandom = value;
    switch (static_cast<int>(value))
    {
    case 10000: return static_cast<float>(vm->integerRegisters[0]);
    case 10001: return static_cast<float>(vm->integerRegisters[1]);
    case 10002: return static_cast<float>(vm->integerRegisters[2]);
    case 10003: return static_cast<float>(vm->integerRegisters[3]);
    case 10004: return vm->floatRegisters[0];
    case 10005: return vm->floatRegisters[1];
    case 10006: return vm->floatRegisters[2];
    case 10007: return vm->floatRegisters[3];
    case 10008: return static_cast<float>(vm->integerParameters[0]);
    case 10009: return static_cast<float>(vm->integerParameters[1]);
    case 10011:
        narrowedRandom = NextBulletRandomFloat(vm->flags2 & 2 ? &g_AnimationRandomState : &g_TextRandomState);
        return narrowedRandom;
    case 10012:
        narrowedRandom = NextSignedRandomFloat(vm->flags2 & 2 ? &g_AnimationRandomState : &g_TextRandomState);
        return narrowedRandom;
    case 10010:
        if (vm->flags2 & 2)
            narrowedRandom = NextScaledSignedRandomFloat(&g_AnimationRandomState, 3.1415927f);
        else
            narrowedRandom = NextScaledSignedRandomFloat(&g_TextRandomState, 3.1415927f);
        return narrowedRandom;
    case 10013: return vm->origin[0];
    case 10014: return vm->origin[1];
    case 10015: return vm->origin[2];
    case 10023: return vm->rotation[0];
    case 10024: return vm->rotation[1];
    case 10025: return vm->rotation[2];
    case 10016: return g_RuntimeCamera3D.position.x;
    case 10017: return g_RuntimeCamera3D.position.y;
    case 10018: return g_RuntimeCamera3D.position.z;
    case 10019: return g_RuntimeCamera3D.unknown024.x;
    case 10020: return g_RuntimeCamera3D.unknown024.y;
    case 10021: return g_RuntimeCamera3D.unknown024.z;
    case 10022: return static_cast<float>(NextRandom32(vm->flags2 & 2 ? &g_AnimationRandomState : &g_TextRandomState));
    default: return value;
    }
}
