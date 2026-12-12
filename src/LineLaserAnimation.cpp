#include "LineLaserInitialize.hpp"
#include "BulletTransform.hpp"

namespace
{
struct LineLaserAnimationOwner
{
    unsigned char unknown000[0x450];
    short type, color;
};
struct LineLaserAnimationHook
{
    unsigned char unknown000[0x4b8];
    LineLaserAnimationOwner *owner;
};
}

// Resolve the script's color variant through the bullet-type metadata table.
// A negative first variant marks types that keep the requested script.
int __fastcall LineLaserColorScript(CreatedAnimationVmView *vm, int script)
{
    LineLaserAnimationOwner *owner = reinterpret_cast<LineLaserAnimationHook *>(vm)->owner;
    int type = owner->type;
    if (*reinterpret_cast<const int *>(g_BulletSprites[type].unknown004) >= 0)
    {
        const int *scripts = reinterpret_cast<const int *>(g_BulletSprites[0].unknown004);
        script = scripts[type * (sizeof(BulletSpriteMetadata) / sizeof(int)) + owner->color * 4 + script];
    }
    return script;
}
