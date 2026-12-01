#include "MenuLoadWorker.hpp"

extern "C" unsigned int __stdcall MenuLoadWorkerProbe(MenuLoadWorkerView *view)
{
    g_MenuLoadWorker = view;
    return MenuLoadThreadEntry();
}
