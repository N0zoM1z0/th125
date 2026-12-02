#include "PlayerPhotoStorage.hpp"
#include "PlayerPhotoLifecycle.hpp"
#include "AnimationDocumentMarks.hpp"
#include "AnimationRuntime.hpp"
#include "CallbackTaskRuntime.hpp"
#include <string.h>

OwnedPlayerPhoto::OwnedPlayerPhoto()
{
    // The native constructor clears the complete allocation after the VM array
    // constructors have run, then publishes this same allocation.
    memset(this,0,sizeof(*this));
    g_PhotoCamera=reinterpret_cast<PhotoCameraView *>(this);
}

OwnedPlayerPhoto::~OwnedPlayerPhoto()
{
    reinterpret_cast<CallbackTaskRuntimeView *>(g_CallbackTaskManager)->RemoveTaskLocked(tickTask);
    reinterpret_cast<CallbackTaskRuntimeView *>(g_CallbackTaskManager)->RemoveTaskLocked(drawTask);
    reinterpret_cast<CallbackTaskRuntimeView *>(g_CallbackTaskManager)->RemoveTaskLocked(overlayTask);
    MarkDocumentVms(reinterpret_cast<AnimationVmRemovalManagerView *>(g_AnimationManager),document);
    g_PhotoCamera=0;
}

OwnedPlayerPhoto *CreatePlayerPhoto()
{
    OwnedPlayerPhoto *photo=new OwnedPlayerPhoto;
    if (InitializePlayerPhoto(reinterpret_cast<PhotoCameraView *>(photo)))
    {
        delete photo;
        return 0;
    }
    return photo;
}
