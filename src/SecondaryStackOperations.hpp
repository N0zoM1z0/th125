#pragma once
#include "SecondaryScriptCore.hpp"

int __stdcall PushSecondaryValue(SecondaryStack *self, char type, const void *value);
int __stdcall PopSecondaryValue(SecondaryStack *self, char requested, void *output);
int __stdcall BeginSecondaryStackFrame(SecondaryStack *self, int bytes);
int __stdcall EndSecondaryStackFrame(SecondaryStack *self);
