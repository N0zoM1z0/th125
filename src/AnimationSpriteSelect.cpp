#include "AnimationSpriteSelect.hpp"
#include "AnimationCreation.hpp"

namespace
{
struct SpriteSelectionView
{
    unsigned char beforeDimensions[0x60];
    float width, height;
    unsigned char beforeUv[0x84 - 0x68];
    float u00, v00, u10, v10, u01, v01, u11, v11;
    unsigned char beforeMatrices[0x304 - 0xa4];
    D3DMATRIX transform, world, texture;
};

typedef char SpriteDimensionsOffset[(offsetof(SpriteSelectionView, width) == 0x60) ? 1 : -1];
typedef char SpriteUvOffset[(offsetof(SpriteSelectionView, u00) == 0x84) ? 1 : -1];
typedef char SpriteWorldOffset[(offsetof(SpriteSelectionView, world) == 0x344) ? 1 : -1];
typedef char SpriteTextureOffset[(offsetof(SpriteSelectionView, texture) == 0x384) ? 1 : -1];

__forceinline void Identity(D3DMATRIX &matrix)
{
    matrix._12 = matrix._13 = matrix._14 = matrix._21 = matrix._23 = matrix._24 =
    matrix._31 = matrix._32 = matrix._34 = matrix._41 = matrix._42 = matrix._43 = 0.0f;
    matrix._11 = matrix._22 = matrix._33 = matrix._44 = 1.0f;
}
}

int __stdcall SelectPlayerCameraSprite(CreatedAnimationVmView *vm,
    AnimationDocumentView *document, int spriteIndex)
{
    if (!document->data || document->busy)
        return -1;

    vm->spriteIndex = static_cast<short>(spriteIndex);
    vm->sprite = &document->sprites[spriteIndex];
    AnimationSpriteView *sprite = vm->sprite;

    SpriteSelectionView &view = *reinterpret_cast<SpriteSelectionView *>(vm);
    view.u00 = view.u01 = sprite->u0;
    view.u10 = view.u11 = sprite->u1;
    view.v00 = view.v10 = vm->sprite->v0;
    view.v01 = view.v11 = sprite->v1;
    view.width = vm->sprite->width;
    view.height = sprite->height;

    Identity(view.transform);
    Identity(view.texture);
    sprite = vm->sprite;
    view.transform._11 = static_cast<float>(view.width * (1.0 / 256.0));
    view.transform._22 = static_cast<float>(view.height * (1.0 / 256.0));
    view.texture._11 = view.width / sprite->textureWidth * sprite->scaleX;
    view.texture._22 = view.height / sprite->textureHeight * sprite->scaleY;
    view.world = view.transform;
    return 0;
}
