#pragma once
#include "RuntimeSceneAuxOwner.hpp"
#include "StageTimer.hpp"
#include "SelectionCounter.hpp"
#include "AnimationCreation.hpp"

// The published auxiliary scene owns the help-page selector and its images.
struct RuntimeHelpView
{
    unsigned int flags, unknown004;
    CallbackTaskView *tickTask, *drawTask;
    int state;
    StageTimerView time;
    SelectionCounterView selection;
    AnimationVmId ids[10];
    int finished;
    AnimationDocumentView *document;
    unsigned char *image;
    int pageState;
    char filename[128];
    unsigned int imageBytes;
};
typedef char RuntimeHelpSize[(sizeof(RuntimeHelpView) == 0x1bc) ? 1 : -1];
typedef char RuntimeHelpSelectionOffset[(offsetof(RuntimeHelpView, selection) == 0x28) ? 1 : -1];
typedef char RuntimeHelpIdsOffset[(offsetof(RuntimeHelpView, ids) == 0x100) ? 1 : -1];
typedef char RuntimeHelpDocumentOffset[(offsetof(RuntimeHelpView, document) == 0x12c) ? 1 : -1];
typedef char RuntimeHelpImageBytesOffset[(offsetof(RuntimeHelpView, imageBytes) == 0x1b8) ? 1 : -1];

void __stdcall CreateHelpAnimation(RuntimeHelpView *help, int script);
void __stdcall HideHelpAnimation(RuntimeHelpView *help, int script);
void __stdcall SelectHelpAnimation(RuntimeHelpView *help, int script);
void __stdcall DeselectHelpAnimation(RuntimeHelpView *help, int script);
void LoadRuntimeHelpImage();
int __stdcall UpdateRuntimeSceneAux(RuntimeSceneAuxOwnerView *owner);
