#include "AnimationDocumentLifetime.hpp"

int LoadBulletManagerResources();
int ReleaseBulletManagerResources();

extern "C" int __stdcall BulletManagerResourcesProbe(int operation, int index, const char *name)
{
    if (operation == 0) return LoadBulletManagerResources();
    if (operation == 1) return ReleaseBulletManagerResources();
    return LoadAnimationDocumentSlot(index, name) != 0;
}
