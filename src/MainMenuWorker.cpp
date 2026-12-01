#include "MainMenuWorker.hpp"

MainMenuWorkerView *g_MainMenuWorker;
MainMenuFileView *g_MainMenuFile;

// Actual factory entries; implementations and nominal API names remain open.
void *CreateMenuSystem436010();
void *CreateMenuSystem407710();
void *CreateMenuSystem41F2D0();
void *CreateMenuSystem43EE20();
void *__stdcall CreateMenuFile410A20(const char *filename);
void *CreateMenuSystem41B780();

unsigned int LoadMainMenuWorker()
{
    MainMenuWorkerView *view = g_MainMenuWorker;
    CreateMenuSystem436010();
    CreateMenuSystem407710();
    CreateMenuSystem41F2D0();
    CreateMenuSystem43EE20();
    CreateMenuFile410A20(view->filenames[view->selected]);
    CreateMenuSystem41B780();
    view->counter.count = g_MainMenuFile->counts->count;
    view->counter.Move(1);
    view->counter.Move(-1);
    view->state = 1;
    return 0;
}

unsigned int MainMenuLoadThreadEntry()
{
    LoadMainMenuWorker();
    return 0;
}
