#pragma once
#include "BgmFade.hpp"

struct tWAVEFORMATEX;

struct BgmBufferDescriptor
{
    DWORD size, flags, bytes, reserved;
    tWAVEFORMATEX *format;
    GUID algorithm;
};

struct BgmDirectSoundView : IUnknown
{
    virtual HRESULT __stdcall CreateSoundBuffer(BgmBufferDescriptor *, BgmSoundBufferView **, IUnknown *) = 0;
};

struct BgmBufferNotification
{
    DWORD offset;
    HANDLE event;
};

struct BgmDirectSoundNotifyView : IUnknown
{
    virtual HRESULT __stdcall SetNotificationPositions(DWORD, const BgmBufferNotification *) = 0;
};

struct BgmBufferResourcesView
{
    unsigned char prefix[0x38];
    BgmBufferDescriptor descriptor;
    BgmDirectSoundView **device;
    unsigned char unknown060[0x14];
    HANDLE notificationEvent;
};

typedef char BgmBufferDescriptorSize[(sizeof(BgmBufferDescriptor) == 0x24) ? 1 : -1];
typedef char BgmBufferDeviceOffset[(offsetof(BgmBufferResourcesView, device) == 0x5c) ? 1 : -1];
typedef char BgmBufferNotifyEventOffset[(offsetof(BgmBufferResourcesView, notificationEvent) == 0x74) ? 1 : -1];

extern const GUID g_BgmNotifyInterface;
HRESULT __stdcall RebuildBgmBuffers(BgmFadePlayerView *player);
