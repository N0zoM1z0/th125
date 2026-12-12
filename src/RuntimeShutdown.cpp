#include "RuntimeShutdown.hpp"
#include "AnimationCreation.hpp"
#include "AnimationDocumentLifetime.hpp"
#include "Archive.hpp"
#include "BgmCommandDispatch.hpp"
#include "BgmCommandQueue.hpp"
#include "BulletSoundQueue.hpp"
#include "PbgResourceSession.hpp"
#include "RuntimeFrameTimingLifecycle.hpp"
#include "RuntimeThread.hpp"
#include "SceneRendererWorldBuffer.hpp"
#include "SoundEffectLoad.hpp"
#include "TextSurface.hpp"
#include <stdlib.h>

void __stdcall ReleaseRuntimeSceneOwners(MainRuntimeView *runtime);

namespace
{
struct ShutdownInputDevice;
struct ShutdownInputVtable
{
    void *unknown000[8];
    HRESULT (__stdcall *unacquire)(ShutdownInputDevice *);
};
struct ShutdownInputDevice
{
    const ShutdownInputVtable *vtable;
};
struct ShutdownInputView
{
    unsigned char unknown000[0xc];
    IUnknown *input;
    unsigned char unknown010[0x10];
    ShutdownInputDevice *keyboard, *joystick;
};

struct ShutdownStorageView
{
    unsigned char unknown000[0x1bc];
    CreatedAnimationVmView *primaryVm, *secondaryVm, *overlayVm;
    unsigned char unknown1c8[0x7f0 - 0x1c8];
    RuntimeThreadView sceneWorker;
    unsigned char unknown80c[0x9a4 - 0x80c];
    void *workerData;
};

typedef char ShutdownDevicesOffset[(offsetof(ShutdownInputView, keyboard) == 0x20 &&
    offsetof(ShutdownInputView, joystick) == 0x24) ? 1 : -1];
typedef char ShutdownStorageOffsets[(offsetof(ShutdownStorageView, sceneWorker) == 0x7f0 &&
    offsetof(ShutdownStorageView, workerData) == 0x9a4) ? 1 : -1];

__forceinline void ReleaseShutdownDocument(int index)
{
    AnimationDocumentView *&slot = reinterpret_cast<AnimationDocumentSlotsView *>(g_AnimationManager)->documents[index];
    if (slot)
    {
        DestroyAnimationDocumentContents(slot);
        delete slot;
        slot = 0;
    }
}

__forceinline void ReleaseInputDevice(ShutdownInputDevice *&device)
{
    if (device)
    {
        device->vtable->unacquire(device);
        if (device)
        {
            reinterpret_cast<IUnknown *>(device)->Release();
            device = 0;
        }
    }
}
}

void ReleaseRuntimeShutdownDocuments()
{
    ReleaseShutdownDocument(24);
    ReleaseShutdownDocument(25);
    ReleaseShutdownDocument(23);
}

int __stdcall ShutdownRuntime(MainRuntimeView *runtime)
{
    while (DispatchAudioCommands()) {}
    ReleaseRuntimeShutdownDocuments();
    ShutdownStorageView &storage = reinterpret_cast<ShutdownStorageView &>(g_MainRuntime);
    g_SoundEffectLoadState = 2;
    storage.sceneWorker.Stop();
    if (storage.workerData)
    {
        free(storage.workerData);
        storage.workerData = 0;
    }
    ReleaseRuntimeSceneOwners(&g_MainRuntime);
    RuntimeFrameTimingOwner *timing = static_cast<RuntimeFrameTimingOwner *>(g_RuntimeFrameTiming);
    if (timing)
        delete timing;
    IDirect3DVertexBuffer9 *&world = reinterpret_cast<SceneWorldQuadBufferView *>(g_AnimationManager)->worldVertices;
    if (world)
    {
        world->Release();
        world = 0;
    }
    EnqueueBgmCommand(reinterpret_cast<BgmCommandQueueView *>(&g_BulletSoundPlayer), 4, "dummy", 0);
    ReleaseTextSurface();
    DeleteObject(g_TextFont0);
    DeleteObject(g_TextFont2);
    DeleteObject(g_TextFont1);
    DeleteObject(g_TextFontDefault);
    ShutdownInputView &devices = *reinterpret_cast<ShutdownInputView *>(runtime);
    ReleaseInputDevice(devices.keyboard);
    ReleaseInputDevice(devices.joystick);
    if (devices.input)
    {
        devices.input->Release();
        devices.input = 0;
    }
    ReleasePbgResourceSession(reinterpret_cast<PbgResourceSessionView *>(&g_GameArchive));
    delete storage.primaryVm;
    storage.primaryVm = 0;
    delete storage.secondaryVm;
    storage.secondaryVm = 0;
    delete storage.overlayVm;
    storage.overlayVm = 0;
    return 0;
}
