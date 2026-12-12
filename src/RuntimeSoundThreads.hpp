#pragma once
#include <Windows.h>

extern HANDLE g_SoundEffectThread;
extern HANDLE g_SoundEffectWorker;

int StopRuntimeSoundThreads();
