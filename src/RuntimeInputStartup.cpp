#include "RuntimeDirectInput.hpp"
#include "RuntimeFramePacing.hpp"
#include "ErrorLog.hpp"

extern RuntimeFramePacingView g_RuntimePacing;
extern int g_EnumeratedJoystickIndex;
extern "C" const GUID IID_IDirectInput8A, GUID_SysKeyboard;
extern "C" const RuntimeInputDataFormat c_dfDIKeyboard, c_dfDIJoystick2;
extern "C" HRESULT WINAPI DirectInput8Create(HINSTANCE instance, DWORD version, REFIID iid, void **input, IUnknown *outer);

namespace
{
enum DirectInputSetup
{
    kDirectInputVersion = 0x0800,
    kGameControllerClass = 4,
    kAttachedDevicesOnly = 1,
    kAxisObject = 3,
    kPropertyByObjectId = 2,
    kNonExclusive = 2,
    kForeground = 4,
    kBackground = 8,
    kNoWindowsKey = 0x10
};
}

extern const char g_RuntimeInputCreateFailure[] = "DirectInput \x82\xaa\x8eg\x97p\x82\xc5\x82\xab\x82\xdc\x82\xb9\x82\xf1\r\n";
extern const char g_RuntimeKeyboardFormatFailure[] = "DirectInput SetDataFormat \x82\xaa\x8eg\x97p\x82\xc5\x82\xab\x82\xdc\x82\xb9\x82\xf1\r\n";
extern const char g_RuntimeKeyboardCooperationFailure[] = "DirectInput SetCooperativeLevel \x82\xaa\x8eg\x97p\x82\xc5\x82\xab\x82\xdc\x82\xb9\x82\xf1\r\n";
extern const char g_RuntimeKeyboardInitialized[] = "DirectInput \x82\xcd\x90\xb3\x8f\xed\x82\xc9\x8f\x89\x8a\xfa\x89\xbb\x82\xb3\x82\xea\x82\xdc\x82\xb5\x82\xbd\r\n";
extern const char g_RuntimeJoystickDetected[] = "\x97L\x8c\xf8\x82\xc8\x83p\x83" "b\x83h\x82\xf0\x94\xad\x8c\xa9\x82\xb5\x82\xdc\x82\xb5\x82\xbd\r\n";

BOOL CALLBACK EnumerateRuntimeJoystick(const RuntimeInputDescription *description, void *)
{
    RuntimeDirectInputView &runtime = reinterpret_cast<RuntimeDirectInputView &>(g_MainRuntime);
    RuntimeInputDevice **devices = runtime.joysticks;
    for (int index = 0; index < 1; ++index)
    {
        if (!devices[index])
        {
            runtime.input->vtable->CreateDevice(runtime.input, description->instance, &devices[index], 0);
            return TRUE;
        }
    }
    return FALSE;
}

BOOL CALLBACK SetRuntimeJoystickAxisRange(const RuntimeInputObject *object, void *)
{
    DWORD type = object->type;
    RuntimeInputRange range;
    if (type & kAxisObject)
    {
        range.object = type;
        RuntimeDirectInputView &runtime = reinterpret_cast<RuntimeDirectInputView &>(g_MainRuntime);
        RuntimeInputDevice *device = runtime.joysticks[g_EnumeratedJoystickIndex];
        range.size = sizeof(range);
        range.headerSize = 16;
        range.selector = kPropertyByObjectId;
        range.minimum = -1000;
        range.maximum = 1000;
        // DIPROP_RANGE is the SDK's integer property identifier, not a GUID object.
        if (FAILED(device->vtable->SetProperty(device, *reinterpret_cast<const GUID *>(4), &range)))
            return FALSE;
    }
    return TRUE;
}

void RuntimeDirectInputView::ReleaseInput()
{
    if (input)
    {
        input->vtable->Release(input);
        input = 0;
    }
}

int InitializeRuntimeDirectInput(RuntimeDirectInputView *owner)
{
    HINSTANCE instance = g_RuntimePacing.instance;
    if (owner->configurationFlags & 8)
        return -1;
    if (FAILED(DirectInput8Create(instance, kDirectInputVersion, IID_IDirectInput8A,
        reinterpret_cast<void **>(&owner->input), 0)))
    {
        owner->input = 0;
        AppendLog(&g_RuntimeLog.buffer, g_RuntimeInputCreateFailure);
        return -1;
    }
    if (FAILED(owner->input->vtable->CreateDevice(owner->input, GUID_SysKeyboard, &owner->keyboard, 0)))
    {
        if (owner->input)
        {
            owner->input->vtable->Release(owner->input);
            owner->input = 0;
        }
        AppendLog(&g_RuntimeLog.buffer, g_RuntimeInputCreateFailure);
        return -1;
    }
    if (FAILED(owner->keyboard->vtable->SetDataFormat(owner->keyboard, &c_dfDIKeyboard)))
    {
        if (owner->keyboard)
        {
            owner->keyboard->vtable->Release(owner->keyboard);
            owner->keyboard = 0;
        }
        if (owner->input)
        {
            owner->input->vtable->Release(owner->input);
            owner->input = 0;
        }
        AppendLog(&g_RuntimeLog.buffer, g_RuntimeKeyboardFormatFailure);
        return -1;
    }
    if (FAILED(owner->keyboard->vtable->SetCooperativeLevel(owner->keyboard, g_RuntimePacing.window,
        kNonExclusive | kForeground | kNoWindowsKey)))
    {
        if (owner->keyboard)
        {
            owner->keyboard->vtable->Release(owner->keyboard);
            owner->keyboard = 0;
        }
        owner->ReleaseInput();
        AppendLog(&g_RuntimeLog.buffer, g_RuntimeKeyboardCooperationFailure);
        return -1;
    }
    owner->keyboard->vtable->Acquire(owner->keyboard);
    AppendLog(&g_RuntimeLog.buffer, g_RuntimeKeyboardInitialized);
    owner->input->vtable->EnumDevices(owner->input, kGameControllerClass, EnumerateRuntimeJoystick, 0, kAttachedDevicesOnly);
    RuntimeInputDevice **joystick = &owner->joysticks[0];
    if (*joystick)
    {
        owner->joysticks[0]->vtable->SetDataFormat(owner->joysticks[0], &c_dfDIJoystick2);
        owner->joysticks[0]->vtable->SetCooperativeLevel(owner->joysticks[0], g_RuntimePacing.window, kNonExclusive | kBackground);
        RuntimeDirectInputView &runtime = reinterpret_cast<RuntimeDirectInputView &>(g_MainRuntime);
        runtime.capabilities.size = sizeof(runtime.capabilities);
        owner->joysticks[0]->vtable->GetCapabilities(owner->joysticks[0], &runtime.capabilities);
        g_EnumeratedJoystickIndex = 0;
        owner->joysticks[0]->vtable->EnumObjects(owner->joysticks[0], SetRuntimeJoystickAxisRange, 0, 0);
        AppendLog(&g_RuntimeLog.buffer, g_RuntimeJoystickDetected);
    }
    return 0;
}

unsigned int InitializeRuntimeInput()
{
    RuntimeDirectInputView &runtime = reinterpret_cast<RuntimeDirectInputView &>(g_MainRuntime);
    g_MainRuntime.flags &= ~0xc00u;
    InitializeRuntimeDirectInput(&runtime);
    unsigned int flags = g_MainRuntime.flags;
    flags ^= (flags ^ ((runtime.keyboard != 0) << 10)) & 0x400u;
    flags ^= (flags ^ ((runtime.joysticks[0] != 0) << 11)) & 0x800u;
    g_MainRuntime.flags = flags;
    return flags;
}
