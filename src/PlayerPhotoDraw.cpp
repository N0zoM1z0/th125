#include "PlayerPhotoDraw.hpp"
#include "DebugText.hpp"
#include "PlayerLifecycle.hpp"
#include "AnimationBatchRendering.hpp"
#include "MainRuntime.hpp"
#include <d3d9.h>

// Ordinary source interfaces; the native renderer has private LTCG conventions.
void __stdcall DrawPhotoFrameRectangle(float x, float y, float width, float height, float angle);
void __stdcall DrawBulletAnimation(CreatedAnimationVmView *vm, AnimationManagerView *manager);

struct PhotoBonusTextManagerView : DebugTextManagerView
{
    DebugTextId __cdecl PrintStyled(const CameraVector *position, const char *format, ...);
};

namespace
{
struct PhotoDrawScoreView
{
    int value;
    unsigned char unknown004[0xec-4];
};
struct PhotoDrawScoresView
{
    unsigned char unknown000[0xb20];
    PhotoDrawScoreView scores[11];
};
struct PhotoDrawPlayerView
{
    unsigned char unknown000[0x3834];
    int shotIndex;
    unsigned char unknown3838[0x18];
    float x, y, unknown3858, width, height, unknown3864, angle;
};
struct PhotoDrawFrameView
{
    unsigned char unknown000[0x68];
    CreatedAnimationVmView vms[2];
};
struct PhotoDrawViewportView
{
    unsigned char unknown000[0x500];
    int x, y, width, height;
};
typedef char PhotoDrawScoreSize[(sizeof(PhotoDrawScoreView)==0xec)?1:-1];
typedef char PhotoDrawPlayerCenterOffset[(offsetof(PhotoDrawPlayerView,x)==0x3850)?1:-1];
typedef char PhotoDrawPlayerAngleOffset[(offsetof(PhotoDrawPlayerView,angle)==0x3868)?1:-1];
static __forceinline IDirect3DDevice9 *PhotoDevice()
{
    return static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice);
}
static __forceinline void FlushPhotoBatch()
{
    reinterpret_cast<AnimationDrawBatchView *>(g_AnimationManager)->Flush();
}
}

int __stdcall DrawPlayerPhotoScores(PhotoCameraView *camera)
{
    PhotoDrawScoresView *photo=reinterpret_cast<PhotoDrawScoresView *>(camera);
    int best=0, maximum=0;
    for (int i=0;i<11;++i)
        if (maximum<photo->scores[i].value)
        {
            maximum=photo->scores[i].value;
            best=i;
        }
    for (int i=0;i<reinterpret_cast<PhotoDrawPlayerView *>(g_PlayerSystem)->shotIndex;++i)
    {
        CameraVector position;
        position.x=i<5?112.0f:624.0f;
        position.y=static_cast<float>(448.0-(i%5)*80.0);
        position.z=0;
        PhotoBonusTextManagerView *text=reinterpret_cast<PhotoBonusTextManagerView *>(g_DebugTextManager);
        text->unknown1c814=7;
        text->unknown1c820=2;
        text->unknown1c824=1;
        text->color=i==best?0xffa0ffff:0xffffffff;
        text->PrintStyled(&position,"%d",photo->scores[i].value);
    }
    DebugTextManagerView *text=g_DebugTextManager;
    text->color=0xffffffff;
    text->unknown1c814=0;
    text->unknown1c820=1;
    text->unknown1c824=1;
    return 1;
}

int __stdcall DrawPlayerPhotoFrame(PhotoCameraView *camera)
{
    PhotoDrawFrameView *photo=reinterpret_cast<PhotoDrawFrameView *>(camera);
    if (!(static_cast<unsigned int>(photo->vms[0].default3c4)>>24)) return 1;
    PhotoDrawPlayerView *player=reinterpret_cast<PhotoDrawPlayerView *>(g_PlayerSystem);
    const float x=static_cast<float>(player->x+192.0), y=player->y;
    PhotoDrawViewportView *viewport=reinterpret_cast<PhotoDrawViewportView *>(&g_MainRuntime);
    D3DRECT area={viewport->x,viewport->y,viewport->x+viewport->width,viewport->y+viewport->height};
    PhotoDevice()->Clear(1,&area,D3DCLEAR_ZBUFFER,0,1.0f,0);
    FlushPhotoBatch();
    FlushPhotoBatch();
    PhotoDevice()->SetRenderState(D3DRS_ZWRITEENABLE,TRUE);
    player=reinterpret_cast<PhotoDrawPlayerView *>(g_PlayerSystem);
    DrawPhotoFrameRectangle(static_cast<float>(player->x+320.0),
        static_cast<float>(player->y+16.0),player->width,player->height,player->angle);
    FlushPhotoBatch();
    FlushPhotoBatch();
    PhotoDevice()->SetRenderState(D3DRS_ZFUNC,D3DCMP_LESSEQUAL);
    for (int i=0;i<2;++i)
    {
        CreatedAnimationVmView *vm=&photo->vms[i];
        vm->position.x=static_cast<float>(128.0-(vm->scale040[0]*x-x));
        vm->position.y=static_cast<float>(16.0-(vm->scale040[1]*y-y));
        vm->position.z=0.5f;
        DrawBulletAnimation(vm,g_AnimationManager);
    }
    FlushPhotoBatch();
    FlushPhotoBatch();
    PhotoDevice()->SetRenderState(D3DRS_ZWRITEENABLE,FALSE);
    FlushPhotoBatch();
    PhotoDevice()->SetRenderState(D3DRS_ZFUNC,D3DCMP_ALWAYS);
    return 1;
}
