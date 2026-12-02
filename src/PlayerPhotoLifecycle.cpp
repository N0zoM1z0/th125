#include "PlayerPhotoLifecycle.hpp"
#include "AnimationCreation.hpp"
#include "AnimationDocumentLifetime.hpp"
#include "CallbackTask.hpp"
#include "ErrorLog.hpp"
#include "MainRuntime.hpp"

extern const char g_PhotoHudAnmPath[], g_PhotoHudLoadError[];
int __fastcall PhotoUpdateCallback(void *camera);
int __fastcall PhotoMainDrawCallback(void *camera);
int __fastcall PhotoOverlayDrawCallback(void *camera);

namespace
{
struct PhotoInitializationView
{
    unsigned char unknown000[8];
    CallbackTaskView *tickTask, *drawTask;
    unsigned char unknown010[0x68-0x10];
    unsigned char animations[2][0x4bc];
    unsigned char unknown9e0[0xa7c-0x9e0];
    CallbackTaskView *overlayTask;
    unsigned char unknowna80[0xa3e0-0xa80];
    float multiplier;
    AnimationDocumentView *document;
};
struct PhotoBaseDocumentView
{
    unsigned char unknown000[0x588];
    AnimationDocumentView *document;
};
struct PhotoTextDimensionsView
{
    unsigned char unknown000[0x4a4];
    unsigned char height, width;
};
typedef char PhotoInitializationVmOffset[(offsetof(PhotoInitializationView,animations)==0x68)?1:-1];
typedef char PhotoInitializationOverlayOffset[(offsetof(PhotoInitializationView,overlayTask)==0xa7c)?1:-1];
typedef char PhotoInitializationDocumentOffset[(offsetof(PhotoInitializationView,document)==0xa3e4)?1:-1];

static __forceinline CallbackTaskView *CreatePhotoTask(PhotoCameraView *camera, TaskCallback callback)
{
    CallbackTaskView *task=new CallbackTaskView;
    task->callback=callback;
    task->initialize=0;
    task->remove=0;
    task->context=camera;
    task->flags.value=(task->flags.value&~2u)|1;
    return task;
}
static __forceinline void InitializePhotoBaseVm(unsigned char *storage,
    AnimationDocumentView *document,int script)
{
    CreatedAnimationVmView *vm=reinterpret_cast<CreatedAnimationVmView *>(storage);
    ResetCreatedAnimationVm(vm);
    PhotoTextDimensionsView *text=reinterpret_cast<PhotoTextDimensionsView *>(vm);
    text->width=16;
    text->height=16;
    InitializeDocumentAnimation(vm,document,script);
}
}

int __stdcall InitializePlayerPhoto(PhotoCameraView *camera)
{
    PhotoInitializationView *photo=reinterpret_cast<PhotoInitializationView *>(camera);
    photo->document=LoadAnimationDocumentSlot(30,g_PhotoHudAnmPath);
    if (!photo->document)
    {
        AppendLog(&g_RuntimeLog.buffer,g_PhotoHudLoadError);
        return -1;
    }
    photo->multiplier=1.0f;
    CallbackTaskView *task=CreatePhotoTask(camera,PhotoUpdateCallback);
    RegisterTickTask(task,0x12);
    photo->tickTask=task;
    task=CreatePhotoTask(camera,PhotoMainDrawCallback);
    RegisterDrawTask(task,0x38);
    photo->drawTask=task;
    task=CreatePhotoTask(camera,PhotoOverlayDrawCallback);
    RegisterDrawTask(task,0x20);
    photo->overlayTask=task;
    InitializePhotoBaseVm(photo->animations[0],
        reinterpret_cast<PhotoBaseDocumentView *>(&g_MainRuntime)->document,0x53);
    InitializePhotoBaseVm(photo->animations[1],
        reinterpret_cast<PhotoBaseDocumentView *>(&g_MainRuntime)->document,0x54);
    return 0;
}
