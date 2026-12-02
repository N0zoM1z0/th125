#include "AnimationVmSprite.hpp"

struct AnimationSpriteUvView
{
    unsigned char unknown000[0x84];
    float value084, value088, value08c, value090;
    float value094, value098, value09c, value0a0;
};

void __stdcall SetAnimationVmSprite(CreatedAnimationVmView *vm,
    const AnimationSpriteView *sprite)
{
    vm->sprite = const_cast<AnimationSpriteView *>(sprite);
    AnimationSpriteUvView *uv = reinterpret_cast<AnimationSpriteUvView *>(vm);
    uv->value084 = uv->value094 = sprite->u0;
    uv->value08c = uv->value09c = sprite->u1;
    uv->value088 = uv->value090 = sprite->v0;
    uv->value098 = uv->value0a0 = sprite->v1;
}
