#pragma once
#include "DebugText.hpp"

int __stdcall RenderDebugTextPass(DebugTextManagerView *manager, int pass);
// Native entry renderer has two stack arguments and RET 8; body remains open.
void __stdcall RenderDebugTextEntry(DebugTextManagerView *manager, DebugTextEntryView *entry);
