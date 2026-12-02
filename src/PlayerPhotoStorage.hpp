#pragma once
#include "AnimationCreation.hpp"
#include "CallbackTask.hpp"

// Owning layout: exactly two base VMs and thirty bonus VMs participate in C++
// construction/unwind. The remaining photo records and IDs are opaque storage.
struct OwnedPlayerPhoto
{
    unsigned char unknown000[8];
    CallbackTaskView *tickTask, *drawTask;
    unsigned char unknown010[0x68-0x10];
    CreatedAnimationVmView baseVms[2];
    unsigned char unknown9e0[0xa7c-0x9e0];
    CallbackTaskView *overlayTask;
    unsigned char unknowna80[0x14d8-0xa80];
    CreatedAnimationVmView bonusVms[30];
    unsigned char unknowna2e0[0xa3e4-0xa2e0];
    AnimationDocumentView *document;
    unsigned char unknowna3e8[0xc];

    OwnedPlayerPhoto();
    ~OwnedPlayerPhoto();
};

OwnedPlayerPhoto *CreatePlayerPhoto();

typedef char OwnedPlayerPhotoBaseOffset[(offsetof(OwnedPlayerPhoto,baseVms)==0x68)?1:-1];
typedef char OwnedPlayerPhotoBonusOffset[(offsetof(OwnedPlayerPhoto,bonusVms)==0x14d8)?1:-1];
typedef char OwnedPlayerPhotoDocumentOffset[(offsetof(OwnedPlayerPhoto,document)==0xa3e4)?1:-1];
typedef char OwnedPlayerPhotoSize[(sizeof(OwnedPlayerPhoto)==0xa3f4)?1:-1];
