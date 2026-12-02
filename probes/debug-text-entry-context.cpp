#include "DebugTextRendering.hpp"
extern "C" void __stdcall DebugTextEntryProbe(DebugTextManagerView *manager, DebugTextEntryView *entry)
{
    RenderDebugTextEntry(manager, entry);
}
