#include "AnimationCreation.hpp"
#include "AnimationRuntime.hpp"
#include <string.h>

namespace
{
struct BulletAnimationExecutionManagerView
{
    unsigned char unknown000[0xa0];
    unsigned int initializedScripts;
};

static __forceinline void SetBulletScriptFrame(StageTimerView &time, float frame)
{
    if (!(time.flags & 1))
    {
        time.fraction = 0.0f;
        time.current = 0;
        time.previous = -999999;
        time.scale = &g_AnimationTimeScale;
        time.flags |= 1;
    }
    int current = static_cast<int>(frame);
    time.fraction = frame;
    time.current = current;
    time.previous = static_cast<int>(static_cast<unsigned int>(current) - 1);
}
}

void __stdcall InitializeBulletAnimation(CreatedAnimationVmView *vm,
    AnimationDocumentView *document, int script)
{
    if (!document->scripts[script] || document->busy)
    {
        memset(vm, 0, sizeof(*vm));
        return;
    }

    vm->scriptIndex = static_cast<short>(script);
    vm->documentIndex = static_cast<short>(document->index);
    vm->flags &= ~0xc00u;
    unsigned int pendingFlags = (vm->flags2 & ~0x40u) | 0x80;
    vm->document = document;
    vm->flags2 = pendingFlags;
    vm->scriptBegin = document->scripts[script];
    vm->scriptCursor = vm->scriptBegin;

    SetBulletScriptFrame(vm->scriptTime, 0.0f);

    vm->flags &= ~1u;
    reinterpret_cast<AnimationVmView *>(vm)->Advance();
    ++reinterpret_cast<BulletAnimationExecutionManagerView *>(g_AnimationManager)->initializedScripts;
    if ((vm->flags2 & 0xc0) == 0x80)
        vm->flags2 = (vm->flags2 & ~0x80u) | 0x40;
}
