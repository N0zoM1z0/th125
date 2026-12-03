#pragma once
#include <stddef.h>

struct BgmCommandEntry
{
    int type;
    int argument;
    int phase;
    char name[256];
};

struct BgmCommandQueueView
{
    unsigned char beforeCommands[0x20e8];
    // The dispatcher shifts the final slot down, but enqueue never fills it.
    BgmCommandEntry entries[32];
};

typedef char BgmCommandEntrySize[(sizeof(BgmCommandEntry) == 0x10c) ? 1 : -1];
typedef char BgmCommandNameOffset[(offsetof(BgmCommandEntry, name) == 0xc) ? 1 : -1];
typedef char BgmCommandQueueOffset[(offsetof(BgmCommandQueueView, entries) == 0x20e8) ? 1 : -1];

void __stdcall EnqueueBgmCommand(BgmCommandQueueView *queue, int type,
    const char *name, int argument);
