#pragma once
#include "MainRuntime.hpp"

struct RuntimeInputDevice;
struct RuntimeDirectInput;

struct RuntimeInputDescription
{
    DWORD size;
    GUID instance;
};

struct RuntimeInputObject
{
    DWORD size;
    GUID typeGuid;
    DWORD offset, type;
};

struct RuntimeInputRange
{
    DWORD size, headerSize, object, selector;
    LONG minimum, maximum;
};

struct RuntimeInputCapabilities
{
    DWORD size;
    DWORD details[10];
};

struct RuntimeInputDataFormat
{
    DWORD size, objectSize, flags, dataSize, objectCount;
    const void *objects;
};

struct RuntimeDirectInputMethods
{
    void *queryInterface, *addRef;
    ULONG (__stdcall *Release)(RuntimeDirectInput *self);
    HRESULT (__stdcall *CreateDevice)(RuntimeDirectInput *self, REFGUID instance, RuntimeInputDevice **device, IUnknown *outer);
    HRESULT (__stdcall *EnumDevices)(RuntimeDirectInput *self, DWORD kind,
        BOOL (CALLBACK *callback)(const RuntimeInputDescription *, void *), void *context, DWORD flags);
};

struct RuntimeInputDeviceMethods
{
    void *queryInterface, *addRef;
    ULONG (__stdcall *Release)(RuntimeInputDevice *self);
    HRESULT (__stdcall *GetCapabilities)(RuntimeInputDevice *self, RuntimeInputCapabilities *capabilities);
    HRESULT (__stdcall *EnumObjects)(RuntimeInputDevice *self,
        BOOL (CALLBACK *callback)(const RuntimeInputObject *, void *), void *context, DWORD flags);
    void *getProperty;
    HRESULT (__stdcall *SetProperty)(RuntimeInputDevice *self, REFGUID property, const RuntimeInputRange *range);
    HRESULT (__stdcall *Acquire)(RuntimeInputDevice *self);
    void *unacquire, *getDeviceState, *getDeviceData;
    HRESULT (__stdcall *SetDataFormat)(RuntimeInputDevice *self, const RuntimeInputDataFormat *format);
    void *setEventNotification;
    HRESULT (__stdcall *SetCooperativeLevel)(RuntimeInputDevice *self, HWND window, DWORD flags);
};

struct RuntimeDirectInput { const RuntimeDirectInputMethods *vtable; };
struct RuntimeInputDevice { const RuntimeInputDeviceMethods *vtable; };

struct RuntimeDirectInputView
{
    unsigned char unknown000[0xc];
    RuntimeDirectInput *input;
    unsigned char unknown010[0x10];
    RuntimeInputDevice *keyboard, *joysticks[1];
    unsigned char unknown028[4];
    RuntimeInputCapabilities capabilities;
    unsigned char unknown058[0x200 - 0x58];
    DWORD configurationFlags;

    void ReleaseInput();
};

typedef char RuntimeDirectInputOffsets[(offsetof(RuntimeDirectInputView, input) == 0xc &&
    offsetof(RuntimeDirectInputView, keyboard) == 0x20 && offsetof(RuntimeDirectInputView, capabilities) == 0x2c &&
    offsetof(RuntimeDirectInputView, configurationFlags) == 0x200) ? 1 : -1];
typedef char RuntimeInputPropertyOffsets[(offsetof(RuntimeInputDescription, instance) == 4 &&
    offsetof(RuntimeInputObject, type) == 0x18 && sizeof(RuntimeInputRange) == 0x18 &&
    sizeof(RuntimeInputCapabilities) == 0x2c && sizeof(RuntimeInputDataFormat) == 0x18) ? 1 : -1];

int InitializeRuntimeDirectInput(RuntimeDirectInputView *owner);
unsigned int InitializeRuntimeInput();
