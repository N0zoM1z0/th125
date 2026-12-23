#include "PlayerCameraShotResult.hpp"
#include <math.h>

void __stdcall DisplayPlayerCameraPhotoBonuses(const CameraVector *position,
    const PlayerCameraShotSummary *summary, int animated);

namespace
{
struct CameraPhotoHudView
{
    unsigned char unknown000[0x9e0];
    CameraVector center;
    int textureWidth, textureHeight, width, height;
    unsigned char unknown9fc[0xa1c - 0x9fc];
    CameraVector inner[4], outer[4];
    unsigned char unknowna7c[4];
    float angle;
    int slot;
    unsigned char unknowna88[0xa3e8 - 0xa88];
    int successful;
    unsigned int flags;
    int time;
};
struct CameraPhotoRecordView
{
    unsigned char unknown000[0x28];
    PlayerCameraShotSummary summary;
    unsigned char unknown088[0x10];
    int score;
};
struct CameraPhotoPoint { int x, y; };
typedef char CameraPhotoCenterOffset[(offsetof(CameraPhotoHudView,center)==0x9e0)?1:-1];
typedef char CameraPhotoCornersOffset[(offsetof(CameraPhotoHudView,inner)==0xa1c)?1:-1];
typedef char CameraPhotoFlagsOffset[(offsetof(CameraPhotoHudView,flags)==0xa3ec)?1:-1];
typedef char CameraPhotoScoreOffset[(offsetof(CameraPhotoRecordView,score)==0x98)?1:-1];

static __forceinline void RotatePhotoCorner(CameraVector *corner, float sine, float cosine)
{
    float x = corner->x * cosine - corner->y * sine;
    float y = cosine * corner->y + corner->x * sine;
    corner->x = x;
    corner->y = y;
}
}

int __stdcall SubmitPlayerCameraPhoto(int slot, const CameraVector *center,
    int width, int height, float angle, int score, const PlayerCameraShotSummary *summary,
    int successful)
{
    CameraPhotoHudView *hud = reinterpret_cast<CameraPhotoHudView *>(g_PlayerCameraHud);
    if (hud->flags & 1) return -1;
    hud->flags |= 1;
    g_SceneController->flags |= 1;
    hud->time = 0;
    hud->center = *center;
    hud->angle = angle;
    hud->successful = successful;
    hud->width = width;
    hud->height = height;

    CameraVector inner[4];
    inner[0].x = static_cast<float>(-width * 0.5);
    inner[0].y = static_cast<float>(-height * 0.5);
    inner[0].z = 0.0f;
    inner[1].x = static_cast<float>(width * 0.5);
    inner[1].y = static_cast<float>(-height * 0.5);
    inner[1].z = 0.0f;
    inner[2].x = static_cast<float>(width * 0.5);
    inner[2].y = static_cast<float>(height * 0.5);
    inner[2].z = 0.0f;
    inner[3].x = static_cast<float>(-width * 0.5);
    inner[3].y = static_cast<float>(height * 0.5);
    inner[3].z = 0.0f;
    CameraVector outer[4];
    outer[0].x = static_cast<float>((-6 - width) * 0.5);
    outer[0].y = static_cast<float>((-6 - height) * 0.5);
    outer[0].z = 0.0f;
    outer[1].x = static_cast<float>((width + 6) * 0.5);
    outer[1].y = static_cast<float>((-6 - height) * 0.5);
    outer[1].z = 0.0f;
    outer[2].x = static_cast<float>((width + 6) * 0.5);
    outer[2].y = static_cast<float>((height + 6) * 0.5);
    outer[2].z = 0.0f;
    outer[3].x = static_cast<float>((-6 - width) * 0.5);
    outer[3].y = static_cast<float>((height + 6) * 0.5);
    outer[3].z = 0.0f;
    CameraPhotoPoint innerPoints[4], points[4];
    float sine = static_cast<float>(sin(angle));
    float cosine = static_cast<float>(cos(angle));
    for (int i = 0; i < 4; ++i)
    {
        RotatePhotoCorner(&inner[i], sine, cosine);
        innerPoints[i].x = static_cast<int>(inner[i].x);
        innerPoints[i].y = static_cast<int>(inner[i].y);
        RotatePhotoCorner(&outer[i], sine, cosine);
        points[i].x = static_cast<int>(outer[i].x);
        points[i].y = static_cast<int>(outer[i].y);
    }
    int maximumX = -999, maximumY = -999, minimumX = 999, first = 0;
    for (int i = 0; i < 4; ++i)
    {
        if (points[i].x > maximumX) maximumX = points[i].x;
        if (points[i].y > maximumY) maximumY = points[i].y;
        if (points[i].x < minimumX ||
            (points[i].x == minimumX && points[i].y < points[first].y))
        {
            minimumX = points[i].x;
            first = i;
        }
    }
    hud->textureWidth = (maximumX + 2) * 2;
    hud->textureHeight = (maximumY + 2) * 2;
    for (int i = 0; i < 4; ++i)
    {
        hud->inner[i] = inner[(first + i) % 4];
        hud->outer[i] = outer[(first + i) % 4];
    }
    float offsetX = static_cast<float>(maximumX + 2), offsetY = static_cast<float>(maximumY + 2);
    for (int i = 0; i < 4; ++i)
    {
        hud->inner[i].x = offsetX + hud->inner[i].x;
        hud->inner[i].y = offsetY + hud->inner[i].y;
        hud->outer[i].x = offsetX + hud->outer[i].x;
        hud->outer[i].y = offsetY + hud->outer[i].y;
    }
    hud->slot = slot;
    PlayerSystemView *player = g_PlayerSystem;
    CameraVector bonusPosition;
    bonusPosition.x = player->position.y < 320.0f && player->position.x < 0.0f ? 352.0f : 160.0f;
    bonusPosition.y = 80.0f;
    bonusPosition.z = 0.0f;
    CameraPhotoRecordView *record = reinterpret_cast<CameraPhotoRecordView *>(
        reinterpret_cast<unsigned char *>(hud) + 0xa88 + slot * 0xec);
    record->score = score;
    if (summary)
    {
        unsigned int *destination = reinterpret_cast<unsigned int *>(&record->summary);
        const unsigned int *source = reinterpret_cast<const unsigned int *>(summary);
        for (int i = 0; i < 24; ++i) destination[i] = source[i];
    }
    DisplayPlayerCameraPhotoBonuses(&bonusPosition, summary, 1);
    AnimationVmView *vm = reinterpret_cast<AnimationVmView *>(reinterpret_cast<unsigned char *>(hud) + 0x68);
    if (vm->interruptCallback) vm->interruptCallback(vm, 3);
    vm->pendingInterrupt = 3;
    vm = reinterpret_cast<AnimationVmView *>(reinterpret_cast<unsigned char *>(hud) + 0x524);
    if (vm->interruptCallback) vm->interruptCallback(vm, 3);
    vm->pendingInterrupt = 3;
    return 0;
}
