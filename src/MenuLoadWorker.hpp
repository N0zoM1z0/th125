#pragma once
#include <stddef.h>
#include <string.h>
#include "SelectionCounter.hpp"

struct MenuOwnedResourceView;
struct MenuOwnedResourceVtableView
{
    void *unknown[5];
    void (__thiscall *release)(MenuOwnedResourceView *, unsigned int);
};
struct MenuOwnedResourceView
{
    MenuOwnedResourceVtableView *vtable;
};

struct MenuParserView;
struct MenuParserVtableView
{
    void (__thiscall *load)(MenuParserView *, unsigned char *);
};
extern const MenuParserVtableView g_MenuParserVtable;

// Physical parser extent and first dispatch slot; nominal class remains open.
struct MenuParserView
{
    const MenuParserVtableView *vtable;
    unsigned char unknown004[4];
    int count;
    unsigned char unknown00c[0x1090 - 0xc];
    unsigned int unknown1090, unknown1094;

    MenuParserView()
    {
        vtable = &g_MenuParserVtable;
        unknown1090 = 0;
        unknown1094 = 0;
        memset(this, 0, sizeof(*this));
    }
};

struct MenuLoadWorkerView
{
    unsigned char unknown000[0x30];
    int state;
    const char **filenames;
    unsigned char unknown038[0x114 - 0x38];
    int selected;
    unsigned char unknown118[0x1ec - 0x118];
    SelectionCounterView counter;
    unsigned char unknown2c4[0x2d8 - 0x2c4];
    MenuParserView *parser;
    MenuOwnedResourceView *resource;
    unsigned char *data;
};

extern MenuLoadWorkerView *g_MenuLoadWorker;
unsigned int LoadMenuWorker();
unsigned int MenuLoadThreadEntry();

typedef char MenuLoadWorkerSize[(sizeof(MenuLoadWorkerView) == 0x2e4) ? 1 : -1];
typedef char MenuLoadWorkerParserOffset[(offsetof(MenuLoadWorkerView, parser) == 0x2d8) ? 1 : -1];
typedef char MenuLoadWorkerSelectedOffset[(offsetof(MenuLoadWorkerView, selected) == 0x114) ? 1 : -1];
typedef char MenuLoadWorkerCursorOffset[(offsetof(MenuLoadWorkerView, counter) == 0x1ec) ? 1 : -1];
typedef char MenuLoadWorkerCountOffset[(offsetof(MenuLoadWorkerView, counter) + offsetof(SelectionCounterView, count) == 0x1f4) ? 1 : -1];
typedef char MenuParserSize[(sizeof(MenuParserView) == 0x1098) ? 1 : -1];
typedef char MenuResourceReleaseOffset[(offsetof(MenuOwnedResourceVtableView, release) == 0x14) ? 1 : -1];
