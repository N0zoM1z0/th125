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

struct PhotoBonusRows
{
    PhotoBonusHudView *originalHud, *hud;
    CameraVector origin, cursor;
    int count, layer, animated;

    __forceinline void Image(int sprite)
    {
        if (!animated)
            CreateCameraPhotoBonusVm(&hud->animationIds[count], &cursor, sprite, layer);
        else
            InitializeCameraPhotoBonusVm(reinterpret_cast<AnimationVmView *>(hud->animations[count]),
                &cursor, sprite, layer);
    }
    __forceinline DebugTextManagerView *BeginValue(int sprite)
    {
        DebugTextManagerView *text;
        if (!animated)
        {
            CreateCameraPhotoBonusVm(&hud->animationIds[count], &cursor, sprite, layer);
            text = g_DebugTextManager;
            text->unknown1c81c = 1000000;
        }
        else
        {
            InitializeCameraPhotoBonusVm(reinterpret_cast<AnimationVmView *>(hud->animations[count]),
                &cursor, sprite, layer);
            text = g_DebugTextManager;
            text->unknown1c81c = 200;
        }
        cursor.x = static_cast<float>(cursor.x + 135.0);
        text->unknown1c828 = layer;
        return text;
    }
    __forceinline void FinishValue(DebugTextId id)
    {
        cursor.x = origin.x;
        cursor.y = static_cast<float>(cursor.y + 12.0);
        layer += 4;
        originalHud->textIds[count] = id;
        ++count;
        hud = reinterpret_cast<PhotoBonusHudView *>(g_PlayerCameraHud);
    }
    __forceinline void Integer(int sprite, const char *format, const int &value)
    {
        DebugTextManagerView *text = BeginValue(sprite);
        FinishValue(text->PrintStyled(&cursor, format, value));
    }
    __forceinline void Multiplier(int sprite, double value)
    {
        DebugTextManagerView *text = BeginValue(sprite);
        FinishValue(text->PrintStyled(&cursor, "*%2.2f", value));
    }
};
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

void __stdcall DisplayPlayerCameraPhotoBonuses(const CameraVector *position,
    const PlayerCameraShotSummary *summary, int animated)
{
    PhotoBonusRows rows;
    rows.originalHud = rows.hud = reinterpret_cast<PhotoBonusHudView *>(g_PlayerCameraHud);
    rows.origin = rows.cursor = *position;
    rows.cursor.y = static_cast<float>(rows.cursor.y + 16.0);
    rows.count = 0;
    rows.layer = 4;
    rows.animated = animated;
    memset(rows.originalHud->animationIds, 0, sizeof(rows.originalHud->animationIds));
    memset(rows.originalHud->textIds, 0, sizeof(rows.originalHud->textIds));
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
    rows.hud->flags &= ~8u;

    if (summary->flags & 0x100000) rows.Integer(0x37, "%d", summary->basePoints);
    if (summary->flags & 0x20)
    {
        rows.Image(0x28);
        rows.cursor.y = static_cast<float>(rows.cursor.y + 12.0);
        rows.layer += 4;
        ++rows.count;
        rows.hud = reinterpret_cast<PhotoBonusHudView *>(g_PlayerCameraHud);
    }
    if (summary->flags & 0x8000000) rows.Integer(0x3e, "+%d", summary->clearBonus);
    if (summary->flags & 0x40) rows.Integer(0x29, "+%d", 300);
    if (summary->flags & 0x80) rows.Integer(0x2a, "+%d", 300);
    if (summary->flags & 0x100) rows.Integer(0x2b, "+%d", 300);
    if (summary->flags & 0x200) rows.Integer(0x2c, "+%d", 300);
    if (summary->flags & 0x400) rows.Integer(0x2d, "+%d", 300);
    if (summary->flags & 0x800) rows.Integer(0x2e, "+%d", 300);
    if (summary->flags & 0x1000) rows.Integer(0x2f, "+%d", 300);
    if (summary->flags & 0x2000) rows.Integer(0x30, "+%d", 900);
    if (summary->flags & 0x4000) rows.Integer(0x31, "+%d", 2100);
    if (summary->flags & 0x10000) rows.Integer(0x33, "+%d", 100);
    if (summary->flags & 0x20000) rows.Integer(0x34, "+%d", 100);
    if (summary->flags & 0x40000) rows.Integer(0x35, "+%d", 0);
    if (summary->flags & 0x80000) rows.Integer(0x36, "+%d", 0);
    if (summary->flags & 0x10) rows.Integer(0x27, "+%d", summary->nearbyBonus);
    if (summary->flags & 0x400000) rows.Integer(0x3a, "+%d", summary->closeBonus);
    if (summary->flags & 0x1000000) rows.Integer(0x3b, "+%d", summary->directionBonus);
    if (summary->flags & 0x4000000) rows.Integer(0x3d, "+%d", summary->directionBonus);
    if (summary->flags & 0x2000000) rows.Integer(0x3c, "+%d", summary->directionBonus);
    if (summary->flags & 0x10000000) rows.Integer(0x41, "+%d", 666);

    rows.cursor.y = static_cast<float>(rows.cursor.y + 6.0);
    if (summary->flags & 1) rows.Multiplier(0x23, summary->distanceMultiplier);
    if (summary->flags & 2) rows.Multiplier(0x24, 1.2f);
    if (summary->flags & 4) rows.Multiplier(0x25, 1.5f);
    if (summary->flags & 8) rows.Multiplier(0x26, summary->healthMultiplier);
    if (summary->flags & 0x800000) rows.Multiplier(0x39, summary->angleMultiplier);
    if (summary->flags & 0x8000)
    {
        // Native passes an integer zero to this floating conversion. Its second
        // vararg word is unspecified caller-stack storage; do not invent a value.
        DebugTextManagerView *manager = rows.BeginValue(0x32);
        rows.FinishValue(manager->PrintStyled(&rows.cursor, "*%2.2f", 0));
    }
    rows.cursor.y = static_cast<float>(rows.cursor.y + 12.0);
    if (summary->flags & 0x200000) rows.Integer(0x38, "%d", summary->score);
    rows.hud->endPosition = rows.cursor;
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
    rows.originalHud->count = rows.count;
}
