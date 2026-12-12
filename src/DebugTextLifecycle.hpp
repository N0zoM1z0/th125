#pragma once
#include "DebugText.hpp"
#include "CallbackTask.hpp"

int __stdcall InitializeDebugTextManager(DebugTextManagerView *self);
void __stdcall ResetDebugTextDefaults(DebugTextManagerView *self);
void __stdcall UpdateDebugTextQueue(DebugTextManagerView *self);
int __stdcall DrawDebugTextOverlay(DebugTextManagerView *self);
int __fastcall DebugTextTickCallback(void *context);
int __fastcall DebugTextDrawCallback(void *context);
int __fastcall DebugTextOverlayCallback(void *context);
