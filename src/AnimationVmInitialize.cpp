#include "AnimationCreation.hpp"
#include "AnimationRuntime.hpp"
#include <string.h>

struct AnimationExecutionManagerView
{
    unsigned char unknown000[0xa0];
    unsigned int initializedScripts;
};

static __forceinline void StartAnimationScript(CreatedAnimationVmView *vm,
    AnimationDocumentView *document, int script)
{
    vm->scriptIndex = static_cast<short>(script);
    vm->documentIndex = static_cast<short>(document->index);
    vm->document = document;
    vm->flags &= ~0xc00u;
    vm->flags2 = (vm->flags2 & ~0x40u) | 0x80;
    vm->scriptBegin = document->scripts[script];
    vm->scriptCursor = vm->scriptBegin;
    StageTimerView *time = &vm->scriptTime;
    if (!(time->flags & 1))
    {
        time->fraction = 0.0f;
        time->current = 0;
        time->previous = -999999;
        time->scale = &g_AnimationTimeScale;
        time->flags |= 1;
    }
    time->current = 0;
    time->previous = -1;
    time->fraction = 0.0f;
    vm->flags &= ~1u;
    reinterpret_cast<AnimationVmView *>(vm)->Advance();
    ++reinterpret_cast<AnimationExecutionManagerView *>(g_AnimationManager)->initializedScripts;
}

static inline void FinishAnimationScript(CreatedAnimationVmView *vm)
{
    if ((vm->flags2 & 0xc0) == 0x80)
        vm->flags2 = (vm->flags2 & ~0x80u) | 0x40;
}

void __stdcall InitializeDocumentAnimation(CreatedAnimationVmView *vm,
    AnimationDocumentView *document, int script)
{
    if (!document->scripts[script] || document->busy)
    {
        memset(vm, 0, sizeof(*vm));
        return;
    }
    ResetCreatedAnimationVm(vm);
    StartAnimationScript(vm, document, script);
    vm->scaleX = 1.0f;
    vm->scaleY = 1.0f;
    FinishAnimationScript(vm);
}

void __stdcall InitializePositionedDocumentAnimation(CreatedAnimationVmView *vm,
    AnimationDocumentView *document, int script, const CameraVector *position)
{
    if (!document->scripts[script] || document->busy)
    {
        memset(vm, 0, sizeof(*vm));
        return;
    }
    ResetCreatedAnimationVm(vm);
    vm->origin = *position;
    StartAnimationScript(vm, document, script);
    FinishAnimationScript(vm);
}
