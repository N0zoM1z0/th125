#include "EnemyAttachmentAnimation.hpp"

extern "C" AnimationVmId *__stdcall EnemyAttachmentAnimationProbe(AnimationVmId *id,
    AnimationDocumentView *document, int script, int layer)
{
    *id = CreateEnemyAttachmentAnimation(document, script, layer);
    return id;
}
