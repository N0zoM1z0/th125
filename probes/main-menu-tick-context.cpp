#include "MainMenuTick.hpp"

extern "C" int __stdcall MainMenuTickProbe(MainMenuWorkerView *view)
{
    return view->Tick();
}
