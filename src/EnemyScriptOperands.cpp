#include "EnemyActorMotion.hpp"
#include "SecondaryScriptValues.hpp"

namespace EnemyPhoto
{
int PhotoEnemyMovement::ReadScriptInt(int slot) const
{
    return ReadSecondaryIntArgument(CurrentScript(), slot);
}

float PhotoEnemyMovement::ReadScriptFloat(int slot) const
{
    return ReadSecondaryFloatArgument(CurrentScript(), slot);
}

int *PhotoEnemyMovement::ScriptIntDestination() const
{
    SecondaryVm *vm = CurrentScript();
    const SecondaryInstruction *instruction = vm->instruction;
    if (instruction->references & 1)
    {
        const int reference = reinterpret_cast<const SecondaryValue *>(instruction + 1)->integer;
        if (reference >= 0)
            return reinterpret_cast<int *>(vm->stack.data + (vm->stack.frame + reference));
        return reinterpret_cast<SecondaryGlobalInterface *>(vm->owner)->GlobalIntPointer(reference);
    }
    return 0;
}

float *PhotoEnemyMovement::ScriptFloatDestination(int slot) const
{
    return SecondaryFloatDestination(CurrentScript(), slot);
}

int PhotoEnemyMovement::ReadPackedScriptInt(int slot, int value) const
{
    SecondaryVm *vm = CurrentScript();
    if (vm->instruction->references & (1u << slot))
        return ReadSecondaryIntReference(vm, value);
    return value;
}

float PhotoEnemyMovement::ReadPackedScriptFloat(int slot, float value) const
{
    SecondaryVm *vm = CurrentScript();
    float result;
    if (vm->instruction->references & (1u << slot))
        result = ReadSecondaryFloatReference(vm, value);
    else
        result = value;
    return result;
}
}
