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
    vm->default3c4 = -1;
    D3DMATRIX *matrix = &vm->transform;
    matrix->_12 = matrix->_13 = matrix->_14 = matrix->_21 =
        matrix->_23 = matrix->_24 = matrix->_31 = matrix->_32 =
        matrix->_34 = matrix->_41 = matrix->_42 = matrix->_43 = 0.0f;
    matrix->_11 = matrix->_22 = matrix->_33 = matrix->_44 = 1.0f;
    vm->flagsLow = 7;
    vm->scriptTime.Clear();
    vm->tween0.Clear();
    vm->tween1.Clear();
    vm->tween2.Clear();
    vm->tween3.Clear();
    vm->tween4.Clear();
    vm->tween5.Clear();
    vm->tween6.Clear();
    vm->tween7.Clear();
    vm->tween8.Clear();
    vm->tween9.Clear();
    vm->flags2 = (vm->flags2 & ~0x80u) | 0x40;
    vm->link.next = 0;
    vm->link.previous = 0;
    vm->link.vm = vm;
    vm->childLink.next = 0;
    vm->childLink.previous = 0;
    vm->childLink.vm = vm;
}
