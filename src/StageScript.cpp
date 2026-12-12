#include "StageScriptCursor.hpp"
#include "AnimationCreation.hpp"

struct StageAnimationTextView
{
    unsigned char unknown000[0x4a4];
    unsigned char height, width;
};

void InitializeStageAnimations()
{
    StageScriptView *stage = g_StageScript;
    stage->tickTask->flags.value |= 2;
    stage->drawTask->flags.value |= 2;
    stage->extraTask->flags.value |= 2;
    int animationIndex = 0;
    for (int objectIndex = 0; objectIndex < stage->file->objectCount; ++objectIndex)
    {
        stage->objects[objectIndex]->enabled = 1;
        StageAnimationRecordView *record = reinterpret_cast<StageAnimationRecordView *>(
            stage->objects[objectIndex] + 1);
        while (record->opcode >= 0)
        {
            CreatedAnimationVmView *vm = &stage->animations[animationIndex];
            int script = record->script;
            AnimationDocumentView *document = stage->document;
            ResetCreatedAnimationVm(vm);
            StageAnimationTextView *text = reinterpret_cast<StageAnimationTextView *>(vm);
            text->width = 16;
            text->height = 16;
            InitializeDocumentAnimation(vm, document, script);
            record->animationIndex = static_cast<short>(animationIndex++);
            record = reinterpret_cast<StageAnimationRecordView *>(
                reinterpret_cast<unsigned char *>(record) + record->size);
        }
    }
    StageScriptCursorView *cursor = StageScriptCursor(stage);
    cursor->instruction = cursor->scriptStart;
}

void DelayStageScene()
{
    StageScriptView *stage = g_StageScript;
    if (!(stage->delay.flags & 1))
    {
        stage->delay.fraction = 0.0f;
        stage->delay.current = 0;
        stage->delay.previous = -999999;
        stage->delay.scale = &g_AnimationTimeScale;
        stage->delay.flags |= 1;
    }
    stage->delay.current = 60;
    stage->delay.fraction = 60.0f;
    stage->delay.previous = 59;
    stage->flags |= 4;
}
