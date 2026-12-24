#include "MainMenuWorker.hpp"
#include "PlayerLifecycle.hpp"
#include "BulletManagerOwnership.hpp"
#include "BulletRewardLifecycle.hpp"
#include "NumericPopupOwnership.hpp"

MainMenuWorkerView *g_MainMenuWorker;
MainMenuFileView *g_MainMenuFile;

// Remaining factory entries have caller-facing declarations only.
void *__stdcall CreateMenuFile410A20(const char *filename);
void *CreateMenuSystem41B780();

unsigned int LoadMainMenuWorker()
{
    MainMenuWorkerView *view = g_MainMenuWorker;
    CreatePlayerSystem();
    CreateBulletManager();
    CreateBulletRewardManager();
    CreateNumericPopup();
    CreateMenuFile410A20(view->filenames[view->fileCounter.index]);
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
