#include "NumericPopupOwnership.hpp"
#include "PlayerLifecycle.hpp"
#include "MainRuntime.hpp"
#include "AnimationBatchRendering.hpp"
#include "AnimationQuadDraw.hpp"

namespace
{
struct PopupRenderRuntimeView
{
    unsigned char unknown000[0x200];
    unsigned int renderFlags;
    unsigned char unknown204[0x990 - 0x204];
    int fogEnabled;
};
struct PopupVmSpriteView
{
    unsigned char unknown000[0x60];
    float width;
    unsigned char unknown064[0x84 - 0x64];
    float u00, v00, u10, v10, u01, v01, u11, v11;
};

__forceinline void BindPopupSprite(CreatedAnimationVmView *vm, AnimationSpriteView *sprite)
{
    PopupVmSpriteView &draw = *reinterpret_cast<PopupVmSpriteView *>(vm);
    vm->sprite = sprite;
    draw.u01 = draw.u00 = sprite->u0;
    draw.v01 = draw.v00 = sprite->v0;
    draw.u10 = draw.u11 = sprite->u1;
    draw.v10 = draw.v11 = sprite->v1;
}
}

int __stdcall DrawNumericPopups(NumericPopupOwner *owner)
{
    PopupRenderRuntimeView &runtime = reinterpret_cast<PopupRenderRuntimeView &>(g_MainRuntime);
    if (!(runtime.renderFlags & 4) && runtime.fogEnabled)
    {
        reinterpret_cast<AnimationDrawBatchView *>(g_AnimationManager)->Flush();
        IDirect3DDevice9 *device = static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice);
        runtime.fogEnabled = 0;
        device->SetRenderState(D3DRS_FOGENABLE, FALSE);
    }
    PlayerSystemView *player = g_PlayerSystem;
    for (int i = 0; i < 13; ++i)
    {
        NumericPopupEntry &popup = owner->entries[i];
        if (!popup.active) continue;
        float spacing = popup.time.current < 8 ?
            static_cast<float>(8.0 / popup.time.fraction) : 8.0f;
        owner->vm.position.x = popup.position.x - popup.digitCount * spacing * 0.5 + 128.0 + 192.0;
        owner->vm.position.y = popup.position.y + 16.0;
        owner->vm.default3c4 = popup.color;
        float dx = player->position.x - popup.position.x;
        float dy = player->position.y - popup.position.y;
        int distance = static_cast<int>(dx * dx + dy * dy);
        int alpha;
        if (distance > 16384) alpha = 208;
        else if (distance > 4096) alpha = (distance - 4096) * 160 / 12288 + 48;
        else alpha = 48;

        int count = popup.digitCount;
        if (!count) continue;
        CreatedAnimationVmView *vm = &owner->vm;
        for (int digitIndex = count - 1; digitIndex >= 0; --digitIndex)
        {
            unsigned char digit = popup.digits[digitIndex];
            if (popup.time.current >= 52 && digit != 10)
            {
                if (popup.time.current < 56)
                    BindPopupSprite(vm, &owner->document->sprites[digit + 207]);
                else
                    BindPopupSprite(vm, &owner->document->sprites[digit + 217]);
            }
            else
                BindPopupSprite(vm, &owner->document->sprites[digit + 196]);

            reinterpret_cast<unsigned char *>(&vm->default3c4)[3] = static_cast<unsigned char>(alpha);
            reinterpret_cast<PopupVmSpriteView *>(vm)->width = vm->sprite->width;
            vm->flags |= 8;
            CalculateDebugTextQuad(vm, &g_DebugTextQuad.vertices[0], &g_DebugTextQuad.vertices[1],
                &g_DebugTextQuad.vertices[2], &g_DebugTextQuad.vertices[3]);
            DrawDebugTextVm(g_AnimationManager, vm, 1);
            vm->position.x += spacing;
        }
        player = g_PlayerSystem;
    }
    return 1;
}
