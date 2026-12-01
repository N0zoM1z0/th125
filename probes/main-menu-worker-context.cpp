#include "MainMenuWorker.hpp"

extern "C" unsigned int __stdcall MainMenuWorkerProbe(MainMenuWorkerView *view, int delta)
{
    g_MainMenuWorker = view;
    view->counter.Save();
    view->counter.Move(delta);
    view->counter.Restore();
    view->loaderThread.Start(reinterpret_cast<RuntimeThreadProcedure>(&MainMenuLoadThreadEntry), view);
    return 0;
}
