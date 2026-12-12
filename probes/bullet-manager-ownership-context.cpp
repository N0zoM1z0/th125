#include "BulletManagerOwnership.hpp"
#include "AnimationDocumentLifetime.hpp"
#include "AnimationDocumentMarks.hpp"

extern "C" int __stdcall BulletManagerOwnershipProbe(OwnedBulletManager *self,
    CallbackTaskView *task, int priority, int operation, const char *name,
    AnimationVmRemovalManagerView *animations, AnimationDocumentView *document)
{
    if (operation == 0) return InitializeBulletManager(self);
    if (operation == 1) return RegisterTickTask(task, priority);
    if (operation == 2) return RegisterDrawTask(task, priority);
    if (operation == 3) return LoadAnimationDocumentSlot(priority, name) != 0;
    if (operation == 4) { MarkDocumentVms(animations, document); return 0; }
    if (operation == 5) return CreateBulletManager() != 0;
    if (operation == 6) DeleteBulletManager();
    else ResetBulletManager();
    return 0;
}
