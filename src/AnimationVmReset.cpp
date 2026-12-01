#include "AnimationCreation.hpp"
#include <string.h>

void __stdcall ResetCreatedAnimationVm(CreatedAnimationVmView *vm)
{
    CameraVector position = vm->position;
    int layer = vm->layer;
    memset(vm, 0, sizeof(*vm));
    vm->scale040[0] = 1.0f;
    vm->scale040[1] = 1.0f;
    vm->scaleX = 1.0f;
    vm->scaleY = 1.0f;
    vm->scale058[0] = 1.0f;
    vm->scale058[1] = 1.0f;
    vm->layer = layer;
    vm->position = position;
    vm->lastInstructionTime = -1;
    D3DMATRIX *matrix = &vm->transform;
    matrix->_12 = matrix->_13 = matrix->_14 = matrix->_21 =
        matrix->_23 = matrix->_24 = matrix->_31 = matrix->_32 =
        matrix->_34 = matrix->_41 = matrix->_42 = matrix->_43 = 0.0f;
    matrix->_11 = matrix->_22 = matrix->_33 = matrix->_44 = 1.0f;
    vm->flagsLow = 7;
    vm->scriptTime.current = 0;
    vm->scriptTime.fraction = 0.0f;
    vm->scriptTime.previous = -999999;
    vm->tweenDuration0 = 0;
    vm->tweenDuration1 = 0;
    vm->tweenDuration2 = 0;
    vm->tweenDuration3 = 0;
    vm->tweenDuration4 = 0;
    vm->tweenDuration5 = 0;
    vm->tweenDuration6 = 0;
    vm->tweenDuration7 = 0;
    vm->tweenDuration8 = 0;
    vm->tweenDuration9 = 0;
    vm->flags2 = (vm->flags2 & ~0x80u) | 0x40;
    vm->link.next = 0;
    vm->link.previous = 0;
    vm->link.vm = vm;
    vm->childLink.next = 0;
    vm->childLink.previous = 0;
    vm->childLink.vm = vm;
}
