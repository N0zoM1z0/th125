#include "DebugTextLifecycle.hpp"
#include "AnimationCreation.hpp"
#include "AnimationDocumentLifetime.hpp"
#include "AnimationSpriteSelect.hpp"
#include "ErrorLog.hpp"

namespace
{
struct DebugTextSceneView
{
    unsigned char unknown000[0xc];
    CallbackTaskView *tick, *draw;
    CreatedAnimationVmView textVm, overlayVm;
    unsigned char unknown98c[0x1c83c - 0x98c];
    AnimationDocumentView *document;
    unsigned char unknown1c840[8];
    CallbackTaskView *overlay;
};
typedef char DebugTextSceneDocumentOffset[(offsetof(DebugTextSceneView, document) == 0x1c83c) ? 1 : -1];
typedef char DebugTextSceneOverlayOffset[(offsetof(DebugTextSceneView, overlay) == 0x1c848) ? 1 : -1];

__forceinline CallbackTaskView *MakeDebugTextTask(TaskCallback callback, DebugTextManagerView *self)
{
    CallbackTaskView *task = new CallbackTaskView;
    task->callback = callback;
    task->initialize = 0;
    task->remove = 0;
    task->context = self;
    task->flags.value = (task->flags.value & ~2u) | 1u;
    return task;
}
}

extern const char g_DebugTextAnimationFilename[] = "ascii.anm";
extern const char g_DebugTextAnimationError[] = "\x83\x66\x81\x5b\x83\x5e\x82\xaa\x89\xf3\x82\xea\x82\xc4\x82\xa2\x82\xdc\x82\xb7\r\n";

int __stdcall InitializeDebugTextManager(DebugTextManagerView *self)
{
    DebugTextSceneView *scene = reinterpret_cast<DebugTextSceneView *>(self);
    scene->document = LoadAnimationDocumentSlot(2, g_DebugTextAnimationFilename);
    if (!scene->document)
    {
        AppendLog(&g_RuntimeLog.buffer, g_DebugTextAnimationError);
        return -1;
    }
    CallbackTaskView *task = MakeDebugTextTask(DebugTextTickCallback, self);
    RegisterTickTask(task, 4);
    scene->tick = task;
    task = MakeDebugTextTask(DebugTextDrawCallback, self);
    RegisterDrawTask(task, 72);
    scene->draw = task;
    task = MakeDebugTextTask(DebugTextOverlayCallback, self);
    RegisterDrawTask(task, 46);
    scene->overlay = task;

    AnimationDocumentView *document = scene->document;
    CreatedAnimationVmView *vm = &scene->textVm;
    ResetCreatedAnimationVm(vm);
    vm->document = document;
    SelectPlayerCameraSprite(vm, document, 0);
    document = scene->document;
    vm = &scene->overlayVm;
    ResetCreatedAnimationVm(vm);
    vm->document = document;
    SelectPlayerCameraSprite(vm, document, 98);
    return 0;
}
