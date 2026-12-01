#include "SelectionCounter.hpp"

extern "C" int __stdcall SelectionCounterProbe(SelectionCounterView *counter, int delta)
{
    counter->Save();
    int result = counter->Move(delta);
    counter->Restore();
    return result;
}
