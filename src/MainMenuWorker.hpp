#pragma once
#include "SelectionCounter.hpp"
#include "RuntimeThread.hpp"
#include "CameraVector.hpp"

// Observed menu prefix; allocation and later members remain open.
struct MainMenuWorkerView
{
    unsigned char unknown000[0x10];
    RuntimeThreadView loaderThread;
    unsigned char unknown02c[4];
    int state;
    char **filenames;
    int fileCount;
    SelectionCounterView modeCounter, fileCounter;
    SelectionCounterView counter;
    unsigned char unknown2c4[0x784 - 0x2c4];
    CameraVector position;
    int value790;
    unsigned int flags;

    int Tick();
};

struct MenuFileEntryView
{
    const void *script;
    unsigned int unknown004;
};
struct MenuFileCountView
{
    unsigned char unknown000[8];
    int count;
    unsigned char unknown00c[0x8c - 0xc];
    MenuFileEntryView *entries;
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
typedef char MainMenuModeOffset[(offsetof(MainMenuWorkerView, modeCounter) == 0x3c) ? 1 : -1];
typedef char MainMenuFileCounterOffset[(offsetof(MainMenuWorkerView, fileCounter) == 0x114) ? 1 : -1];
typedef char MainMenuPositionOffset[(offsetof(MainMenuWorkerView, position) == 0x784) ? 1 : -1];
typedef char MainMenuWorkerPrefixSize[(sizeof(MainMenuWorkerView) == 0x798) ? 1 : -1];
