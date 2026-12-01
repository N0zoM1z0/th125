#pragma once
#include "MainRuntime.hpp"
#include "RuntimeThread.hpp"

int __stdcall StartRuntimeWorker(MainRuntimeView *runtime, RuntimeThreadProcedure entry);
