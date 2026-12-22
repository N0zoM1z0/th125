#include "PlayerCameraShotResult.hpp"
#include "DebugText.hpp"
#include <string.h>

#include "AnimationVmLookup.hpp"
#include "AnimationSpriteSelect.hpp"

void __stdcall InitializeCameraPhotoBonusVm(AnimationVmView *vm,
    const CameraVector *position, int sprite, int layer);
void __stdcall CreateCameraPhotoBonusVm(AnimationVmId *id,
    const CameraVector *position, int sprite, int layer);

namespace
{
struct PhotoBonusHudView
{
    unsigned char unknown000[0x14d8];
    unsigned char animations[30][0x4bc];
    AnimationVmId animationIds[30];
    DebugTextId textIds[30];
    int count;
    CameraVector endPosition;
    unsigned char unknowna3e0[12];
    unsigned int flags;
};
typedef char PhotoBonusIdsOffset[(offsetof(PhotoBonusHudView,animationIds)==0xa2e0)?1:-1];
typedef char PhotoBonusCountOffset[(offsetof(PhotoBonusHudView,count)==0xa3d0)?1:-1];
typedef char PhotoBonusFlagsOffset[(offsetof(PhotoBonusHudView,flags)==0xa3ec)?1:-1];
}
// Restarts an embedded bonus VM on the photo HUD's document and places it.
void __stdcall InitializeCameraPhotoBonusVm(AnimationVmView *target,
    const CameraVector *position, int sprite, int layer)
{
    CreatedAnimationVmView *vm = reinterpret_cast<CreatedAnimationVmView *>(target);
    AnimationDocumentView *document = g_PlayerCameraHud->document;
    ResetCreatedAnimationVm(vm);
    reinterpret_cast<unsigned char *>(vm)[0x4a5] = 0x10;
    reinterpret_cast<unsigned char *>(vm)[0x4a4] = 0x10;
    InitializeDocumentAnimation(vm, document, 0x24);
    SelectPlayerCameraSprite(vm, g_PlayerCameraHud->document, sprite);
    vm->position = *position;
    *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(vm) + 0x404) = layer;
    *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(vm) + 0x428) = 1;
}

// Creates a free-standing bonus VM, revalidating its id before each step.
void __stdcall CreateCameraPhotoBonusVm(AnimationVmId *id,
    const CameraVector *position, int sprite, int layer)
{
    *id = CreateSecondaryDocumentAnimation(g_PlayerCameraHud->document, 0x26);
    AnimationManagerView *manager = g_AnimationManager;
    AnimationVmView *vm = FindAnimationVm(manager, *id);
    if (vm)
    {
        CreatedAnimationVmView *created = reinterpret_cast<CreatedAnimationVmView *>(vm);
        SelectPlayerCameraSprite(created, created->document, sprite);
    }
    vm = FindAnimationVm(manager, *id);
    if (vm) reinterpret_cast<CreatedAnimationVmView *>(vm)->position = *position;
    vm = FindAnimationVm(manager, *id);
    if (!vm) id->value = 0;
    else *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(vm) + 0x404) = layer;
    vm = FindAnimationVm(manager, *id);
    if (!vm) id->value = 0;
    else *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(vm) + 0x428) = 1;
}

// The game's frame keeps the row state in plain locals. Ids are recorded on the
// HUD seen at entry while the VMs follow the HUD global as it is reloaded.
#define PHOTO_BONUS_IMAGE(sprite) \
    if (!animated) \
        CreateCameraPhotoBonusVm(&hud->animationIds[count], &cursor, sprite, layer); \
    else \
        InitializeCameraPhotoBonusVm(reinterpret_cast<AnimationVmView *>(hud->animations[count]), \
            &cursor, sprite, layer)

#define PHOTO_BONUS_VALUE(sprite, format, value) \
    { \
        DebugTextManagerView *manager; \
        if (!animated) \
        { \
            CreateCameraPhotoBonusVm(&hud->animationIds[count], &cursor, sprite, layer); \
            manager = g_DebugTextManager; \
            manager->unknown1c81c = 1000000; \
        } \
        else \
        { \
            InitializeCameraPhotoBonusVm(reinterpret_cast<AnimationVmView *>(hud->animations[count]), \
                &cursor, sprite, layer); \
            manager = g_DebugTextManager; \
            manager->unknown1c81c = 200; \
        } \
        cursor.x = static_cast<float>(cursor.x + 135.0); \
        manager->unknown1c828 = layer; \
        originalHud->textIds[count] = manager->PrintStyled(&cursor, format, value); \
        cursor.x = origin.x; \
        cursor.y = static_cast<float>(cursor.y + 12.0); \
        layer += 4; \
        ++count; \
        hud = reinterpret_cast<PhotoBonusHudView *>(g_PlayerCameraHud); \
    }

void __stdcall DisplayPlayerCameraPhotoBonuses(const CameraVector *position,
    const PlayerCameraShotSummary *summary, int animated)
{
    PhotoBonusHudView *originalHud = reinterpret_cast<PhotoBonusHudView *>(g_PlayerCameraHud);
    PhotoBonusHudView *hud = originalHud;
    CameraVector origin = *position;
    CameraVector cursor = *position;
    cursor.y = static_cast<float>(cursor.y + 16.0);
    int count = 0;
    int layer = 4;
    memset(originalHud->animationIds, 0, sizeof(originalHud->animationIds));
    memset(originalHud->textIds, 0, sizeof(originalHud->textIds));
    DebugTextManagerView *text = g_DebugTextManager;
    text->unknown1c814 = 7;
    text->unknown1c820 = 2;
    text->unknown1c824 = 1;
    text->unknown1c828 = 0;
    if (animated)
    {
        text->unknown1c7fc = 2;
        text->unknown1c81c = 180;
        text->color = 0xffffffff;
        text->unknown1c7f8 = 0xffff4080;
        text->unknown1c82c = 1;
        text->unknown1c818 = 1;
    }
    else text->unknown1c81c = 1000000;
    hud->flags &= ~8u;

    if (summary->flags & 0x100000) PHOTO_BONUS_VALUE(0x37, "%d", summary->basePoints);
    if (summary->flags & 0x20)
    {
        PHOTO_BONUS_IMAGE(0x28);
        cursor.y = static_cast<float>(cursor.y + 12.0);
        layer += 4;
        ++count;
        hud = reinterpret_cast<PhotoBonusHudView *>(g_PlayerCameraHud);
    }
    if (summary->flags & 0x8000000) PHOTO_BONUS_VALUE(0x3e, "+%d", summary->clearBonus);
    if (summary->flags & 0x40) PHOTO_BONUS_VALUE(0x29, "+%d", 300);
    if (summary->flags & 0x80) PHOTO_BONUS_VALUE(0x2a, "+%d", 300);
    if (summary->flags & 0x100) PHOTO_BONUS_VALUE(0x2b, "+%d", 300);
    if (summary->flags & 0x200) PHOTO_BONUS_VALUE(0x2c, "+%d", 300);
    if (summary->flags & 0x400) PHOTO_BONUS_VALUE(0x2d, "+%d", 300);
    if (summary->flags & 0x800) PHOTO_BONUS_VALUE(0x2e, "+%d", 300);
    if (summary->flags & 0x1000) PHOTO_BONUS_VALUE(0x2f, "+%d", 300);
    if (summary->flags & 0x2000) PHOTO_BONUS_VALUE(0x30, "+%d", 900);
    if (summary->flags & 0x4000) PHOTO_BONUS_VALUE(0x31, "+%d", 2100);
    if (summary->flags & 0x10000) PHOTO_BONUS_VALUE(0x33, "+%d", 100);
    if (summary->flags & 0x20000) PHOTO_BONUS_VALUE(0x34, "+%d", 100);
    if (summary->flags & 0x40000) PHOTO_BONUS_VALUE(0x35, "+%d", 0);
    if (summary->flags & 0x80000) PHOTO_BONUS_VALUE(0x36, "+%d", 0);
    if (summary->flags & 0x10) PHOTO_BONUS_VALUE(0x27, "+%d", summary->nearbyBonus);
    if (summary->flags & 0x400000) PHOTO_BONUS_VALUE(0x3a, "+%d", summary->closeBonus);
    if (summary->flags & 0x1000000) PHOTO_BONUS_VALUE(0x3b, "+%d", summary->directionBonus);
    if (summary->flags & 0x4000000) PHOTO_BONUS_VALUE(0x3d, "+%d", summary->directionBonus);
    if (summary->flags & 0x2000000) PHOTO_BONUS_VALUE(0x3c, "+%d", summary->directionBonus);
    if (summary->flags & 0x10000000) PHOTO_BONUS_VALUE(0x41, "+%d", 666);

    cursor.y = static_cast<float>(cursor.y + 6.0);
    if (summary->flags & 1) PHOTO_BONUS_VALUE(0x23, "*%2.2f", summary->distanceMultiplier);
    if (summary->flags & 2) PHOTO_BONUS_VALUE(0x24, "*%2.2f", 1.2f);
    if (summary->flags & 4) PHOTO_BONUS_VALUE(0x25, "*%2.2f", 1.5f);
    if (summary->flags & 8) PHOTO_BONUS_VALUE(0x26, "*%2.2f", summary->healthMultiplier);
    if (summary->flags & 0x800000) PHOTO_BONUS_VALUE(0x39, "*%2.2f", summary->angleMultiplier);
    if (summary->flags & 0x8000)
    {
        // Native passes an integer zero to this floating conversion. Its second
        // vararg word is unspecified caller-stack storage; do not invent a value.
        PHOTO_BONUS_VALUE(0x32, "*%2.2f", 0);
    }
    cursor.y = static_cast<float>(cursor.y + 12.0);
    if (summary->flags & 0x200000) PHOTO_BONUS_VALUE(0x38, "%d", summary->score);
    hud->endPosition = cursor;
    text = g_DebugTextManager;
    text->color = 0xffffffff;
    text->unknown1c7f8 = 0xffffffff;
    text->unknown1c820 = 1;
    text->unknown1c824 = 1;
    text->unknown1c814 = 0;
    text->unknown1c7fc = 0;
    text->unknown1c81c = 0;
    text->unknown1c828 = 0;
    text->unknown1c82c = 0;
    text->unknown1c818 = 0;
    hud->count = count;
}
