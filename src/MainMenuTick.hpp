#pragma once
#include "MainMenuWorker.hpp"
#include "CallbackTask.hpp"
#include "MainMenuInput.hpp"

struct MenuTaskOwnerView
{
    unsigned char unknown000[8];
    CallbackTaskView *tickTask, *drawTask;
};

struct MainMenuSpawnView
{
    CameraVector position;
    unsigned int value0c, value10;
    int initialValue;
    unsigned int flag18, flag1c;
    unsigned int scriptArguments[12];
};

extern MenuTaskOwnerView *g_MenuTaskOwner4B677C, *g_MenuTaskOwner4B68A0;
extern const char g_MainMenuFilePattern[];

typedef char MainMenuSpawnSize[(sizeof(MainMenuSpawnView) == 0x50) ? 1 : -1];
