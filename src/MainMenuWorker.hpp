#pragma once
#include "SelectionCounter.hpp"
#include "RuntimeThread.hpp"

// Observed menu prefix; allocation and later members remain open.
struct MainMenuWorkerView
{
    unsigned char unknown000[0x10];
    RuntimeThreadView loaderThread;
    unsigned char unknown02c[4];
    int state;
    const char **filenames;
    unsigned char unknown038[0x114 - 0x38];
    int selected;
    unsigned char unknown118[0x1ec - 0x118];
    SelectionCounterView counter;
};

struct MenuFileCountView
{
    unsigned char unknown000[8];
    int count;
};
struct MainMenuFileView
{
    unsigned char unknown000[0x9c];
    MenuFileCountView *counts;
};

extern MainMenuWorkerView *g_MainMenuWorker;
extern MainMenuFileView *g_MainMenuFile;
unsigned int LoadMainMenuWorker();
unsigned int MainMenuLoadThreadEntry();

typedef char MainMenuCounterOffset[(offsetof(MainMenuWorkerView, counter) == 0x1ec) ? 1 : -1];
typedef char MainMenuThreadOffset[(offsetof(MainMenuWorkerView, loaderThread) == 0x10) ? 1 : -1];
typedef char MainMenuFileCountsOffset[(offsetof(MainMenuFileView, counts) == 0x9c) ? 1 : -1];
typedef char MainMenuWorkerPrefixSize[(sizeof(MainMenuWorkerView) == 0x2c4) ? 1 : -1];
