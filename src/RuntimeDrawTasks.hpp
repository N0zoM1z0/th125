#pragma once

int __fastcall BeginRuntimeDraw(void *context);
int __fastcall SelectSecondaryRuntimeTarget(void *context);
int __fastcall DrawPrimarySurfaceAnimation(void *context);
int __fastcall SelectPrimaryRuntimeTarget(void *context);
int __fastcall DrawSecondarySurfaceAnimation(void *context);
int __fastcall SelectRuntimeBackBuffer(void *context);
int __fastcall DrawRuntimeSurfaceOverlay(void *context);
int __fastcall EndRuntimeDraw(void *context);
