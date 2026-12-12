#include "SecondaryProgram.hpp"
#include <string.h>

SecondaryInstruction *__stdcall FindSecondarySubroutine(SecondaryProgramView *self,
    const char *name)
{
    int low = 0, high = self->subroutineCount - 1;
    while (low <= high)
    {
        int middle = (high - low) / 2 + low;
        int order = strcmp(name, self->subroutines[middle].name);
        if (!order)
            return reinterpret_cast<SecondaryInstruction *>(self->subroutines[middle].body + 16);
        if (order < 0) high = middle - 1;
        else low = middle + 1;
    }
    return 0;
}
