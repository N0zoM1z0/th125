#include "DebugTextLifecycle.hpp"

namespace
{
struct DebugTextDefaultView
{
    DebugTextManagerView manager;
    int defaultAdvance;
};
typedef char DebugTextAdvanceOffset[(offsetof(DebugTextDefaultView, defaultAdvance) == 0x1c834) ? 1 : -1];
}

void __stdcall ResetDebugTextDefaults(DebugTextManagerView *self)
{
    self->unknown1c80c = 0;
    self->unknown1c800 = 1.0f;
    self->unknown1c810 = 0;
    self->unknown1c804 = 1.0f;
    self->unknown1c808 = 0;
    self->unknown1c814 = 0;
    self->unknown1c818 = 0;
    self->unknown1c81c = 0;
    self->unknown1c828 = 0;
    self->color = 0xffffffff;
    self->unknown1c7fc = 0;
    reinterpret_cast<DebugTextDefaultView *>(self)->defaultAdvance = 9;
    self->unknown1c7f8 = 0xffffffff;
    self->unknown1c820 = 1;
    self->unknown1c824 = 1;
}
