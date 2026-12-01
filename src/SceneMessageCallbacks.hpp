#pragma once

extern int g_MessageAbortRequested;
int __fastcall TickSceneMessageBase(void *context);
int __fastcall TickSceneMessage1(void *context);
int __fastcall TickSceneMessage2(void *context);
int __fastcall TickSceneMessage4(void *context);
int __fastcall TickSceneMessage6(void *context);
int __fastcall TickSceneMessage8(void *context);
int __fastcall RemoveSceneMessage(void *context);
