#include "PlayerPhotoTasks.hpp"
#include "BestShotData.hpp"
#include "AnimationCreation.hpp"
#include "CallbackTask.hpp"
#include "AnimationVmRetire.hpp"
#include "PlayerLifecycle.hpp"
#include "SceneLifecycle.hpp"

// Source interfaces for native private register conventions.
void __stdcall ClearPhotoTexture(AnimationDocumentTextureView *texture);
AnimationVmId __stdcall CreatePhotoMarker(AnimationDocumentView *document,
    const CameraVector *position, int script);

namespace
{
struct PhotoTaskStateView
{
    unsigned char unknown000[8];
    CallbackTaskView *tickTask, *drawTask;
    unsigned int indicatorIds[10], unused038, secondaryIds[10];
    unsigned char unknown064[0xa7c-0x64];
    CallbackTaskView *overlayTask;
    unsigned char unknowna80[0xa3e4-0xa80];
    AnimationDocumentView *document;
};
struct PhotoTaskPlayerView
{
    unsigned char unknown000[0x383c];
    int limit;
};
struct PhotoTaskRefreshView
{
    unsigned char unknown000[0x2604];
    AnimationDocumentView *document;
};
typedef char PhotoTaskIndicatorsOffset[(offsetof(PhotoTaskStateView,indicatorIds)==0x10)?1:-1];
typedef char PhotoTaskSecondaryOffset[(offsetof(PhotoTaskStateView,secondaryIds)==0x3c)?1:-1];
typedef char PhotoTaskOverlayOffset[(offsetof(PhotoTaskStateView,overlayTask)==0xa7c)?1:-1];
typedef char PhotoTaskDocumentOffset[(offsetof(PhotoTaskStateView,document)==0xa3e4)?1:-1];
}

void EnablePlayerPhotoTasks()
{
    PhotoTaskStateView *photo=reinterpret_cast<PhotoTaskStateView *>(g_PhotoCamera);
    photo->tickTask->flags.value|=2;
    photo->drawTask->flags.value|=2;
    photo->overlayTask->flags.value|=2;
    for (int i=0;i<11;++i)
        ClearPhotoTexture(&photo->document->textures[i]);
    if (!photo->indicatorIds[0] && reinterpret_cast<PhotoTaskPlayerView *>(g_PlayerSystem)->limit>0)
        for (int i=0;i<reinterpret_cast<PhotoTaskPlayerView *>(g_PlayerSystem)->limit;++i)
        {
            CameraVector position;
            position.x=i<5?64.0f:576.0f;
            position.y=static_cast<float>(400.0-(i%5)*80.0);
            position.z=0;
            AnimationDocumentView *document=reinterpret_cast<PhotoTaskRefreshView *>(g_SceneRefresh)->document;
            photo->indicatorIds[i]=CreatePhotoMarker(document,&position,13).value;
        }
}

void DisablePlayerPhotoTasks()
{
    PhotoTaskStateView *photo=reinterpret_cast<PhotoTaskStateView *>(g_PhotoCamera);
    photo->tickTask->flags.value&=~2u;
    photo->drawTask->flags.value&=~2u;
    photo->overlayTask->flags.value&=~2u;
    AnimationManagerView *manager=g_AnimationManager;
    for (int i=0;i<10;++i)
    {
        MarkAnimationVmRetired(manager->FindVm(photo->indicatorIds[i]));
        photo->indicatorIds[i]=0;
        MarkAnimationVmRetired(manager->FindVm(photo->secondaryIds[i]));
        photo->secondaryIds[i]=0;
    }
}
