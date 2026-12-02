// Diagnostic LTCG entry; unresolved anchors make the linked image non-runnable.
#include "BulletTransform.hpp"
extern "C" void __stdcall BulletTransformProbe(BulletTransformView *bullet)
{
    bullet->AdvanceTransformProgram();
}
