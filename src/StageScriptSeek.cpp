#include "StageScriptCursor.hpp"

// Opcode 16 labels a point in the stage instruction stream. A negative
// frame terminates the stream; an absent marker leaves the cursor unchanged.
void __fastcall SeekStageScriptMarker(void *unused, int marker)
{
    (void)unused;
    StageScriptCursorView *stage = StageScriptCursor(g_StageScript);
    StageScriptInstruction *cursor = stage->scriptStart;
    while (cursor->frame >= 0)
    {
        if (cursor->opcode == 16 && cursor->firstArgument == marker)
        {
            StageScriptInstruction *next = reinterpret_cast<StageScriptInstruction *>(
                reinterpret_cast<unsigned char *>(cursor) + cursor->byteSize);
            stage->instruction = next;
            StageTimerView &timer = stage->scriptTime;
            int frame = stage->instruction->frame;
            if (!(timer.flags & 1))
            {
                timer.fraction = 0.0f;
                timer.current = 0;
                timer.previous = -999999;
                timer.scale = &g_AnimationTimeScale;
                timer.flags |= 1;
            }
            timer.current = frame;
            timer.previous = static_cast<int>(static_cast<unsigned int>(frame) - 1);
            timer.fraction = static_cast<float>(frame);
            return;
        }
        cursor = reinterpret_cast<StageScriptInstruction *>(
            reinterpret_cast<unsigned char *>(cursor) + cursor->byteSize);
    }
}
