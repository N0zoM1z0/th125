#pragma once
#include "RuntimeThread.hpp"
#include "CallbackTask.hpp"
#include "AnimationCreation.hpp"

struct RuntimeFrontView
{
    unsigned int flags, unknown004;
    CallbackTaskView *tickTask, *drawTask;
    RuntimeThreadView loader;
    unsigned int unknown02c;
    CreatedAnimationVmView vm;
    AnimationVmId animationId;
    AnimationDocumentView *animation;
    int animationState, overlayState, frame;
};
typedef char RuntimeFrontSize[(sizeof(RuntimeFrontView) == 0x500) ? 1 : -1];
typedef char RuntimeFrontVmOffset[(offsetof(RuntimeFrontView, vm) == 0x30) ? 1 : -1];
typedef char RuntimeFrontAnimationOffset[(offsetof(RuntimeFrontView, animation) == 0x4f0) ? 1 : -1];
extern RuntimeFrontView *g_RuntimeFront;

int LoadRuntimeFrontDocuments();
int ReleaseRuntimeFrontResources();
unsigned int LoadRuntimeFrontResources();
int __stdcall InitializeRuntimeFront(RuntimeFrontView *front);
int __stdcall UpdateRuntimeFront(RuntimeFrontView *front);
int __stdcall DrawRuntimeFront(RuntimeFrontView *front);
int __fastcall RuntimeFrontTickCallback(void *context);
int __fastcall RuntimeFrontDrawCallback(void *context);
