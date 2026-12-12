#include "BestShotData.hpp"
#include "ErrorLog.hpp"
#include "ReplaySettingsSnapshot.hpp"
#include "ResourceFile.hpp"
#include "WholeFile.hpp"
#include <d3d9.h>
#include <stdlib.h>
#include <string.h>

namespace
{
struct RuntimeConfigurationView
{
    unsigned char unknown000[0xf4];
    D3DPRESENT_PARAMETERS presentation;
    unsigned char unknown12c[0x1c8 - 0x12c];
    ReplaySettingsSnapshotView settings;
    unsigned char unknown204[0x57c - 0x204];
    int skipRefreshChange;
};

typedef char RuntimeConfigurationOffsets[(offsetof(RuntimeConfigurationView, presentation) == 0xf4 &&
    offsetof(RuntimeConfigurationView, settings) == 0x1c8 &&
    offsetof(RuntimeConfigurationView, skipRefreshChange) == 0x57c) ? 1 : -1];

}

extern const char g_RuntimeConfigMissingLog[] = "\x83\x52\x83\x93\x83\x74\x83\x42\x83\x4f\x83\x66\x81\x5b\x83\x5e\x82\xaa"
    "\x8c\xa9\x82\xc2\x82\xa9\x82\xe7\x82\xc8\x82\xa2\x82\xcc\x82\xc5\x8f\x89\x8a\xfa\x89\xbb\x82\xb5\x82\xdc\x82\xb5\x82\xbd\r\n";
extern const char g_RuntimeConfigInvalidLog[] = "\x83\x52\x83\x93\x83\x74\x83\x42\x83\x4f\x83\x66\x81\x5b\x83\x5e\x82\xaa"
    "\x88\xd9\x8f\xed\x82\xc5\x82\xb5\x82\xbd\x82\xcc\x82\xc5\x8d\xc4\x8f\x89\x8a\xfa\x89\xbb\x82\xb5\x82\xdc\x82\xb5\x82\xbd\r\n";
extern const char g_RuntimeSuppressFogLog[] = "\x83\x74\x83\x48\x83\x4f\x82\xcc\x8e\x67\x97\x70\x82\xf0\x97\x7d\x90\xa7\x82\xb5\x82\xdc\x82\xb7\r\n";
extern const char g_RuntimeReducedColorLog[] = "16Bit \x82\xcc\x83\x65\x83\x4e\x83\x58\x83\x60\x83\x83\x82\xcc\x8e\x67\x97\x70\x82\xf0\x8b\xad\x90\xa7\x82\xb5\x82\xdc\x82\xb7\r\n";
extern const char g_RuntimeWindowedLog[] = "\x83\x45\x83\x42\x83\x93\x83\x68\x83\x45\x83\x82\x81\x5b\x83\x68\x82\xc5\x8b\x4e\x93\xae\x82\xb5\x82\xdc\x82\xb7\r\n";
extern const char g_RuntimeReferenceDeviceLog[] = "\x83\x8a\x83\x74\x83\x40\x83\x8c\x83\x93\x83\x58\x83\x89\x83\x58\x83\x5e\x83\x89\x83\x43\x83\x55\x82\xf0\x8b\xad\x90\xa7\x82\xb5\x82\xdc\x82\xb7\r\n";
extern const char g_RuntimeAlternateInputLog[] = "\x83\x70\x83\x62\x83\x68\x81\x41\x83\x4c\x81\x5b\x83\x7b\x81\x5b\x83\x68\x82\xcc\x93\xfc\x97\xcd\x82\xc9"
    " DirectInput \x82\xf0\x8e\x67\x97\x70\x82\xb5\x82\xdc\x82\xb9\x82\xf1\r\n";
extern const char g_RuntimeMemoryBgmLog[] = "\x82\x61\x82\x66\x82\x6c\x82\xf0\x83\x81\x83\x82\x83\x8a\x82\xc9\x93\xc7\x82\xdd\x8d\x9e\x82\xdd\x82\xdc\x82\xb7\r\n";
extern const char g_RuntimeDisableVsyncLog[] = "\x90\x82\x92\xbc\x93\xaf\x8a\xfa\x82\xf0\x8e\xe6\x82\xe8\x82\xdc\x82\xb9\x82\xf1\r\n";
extern const char g_RuntimeDisableTextDetectionLog[] = "\x95\xb6\x8e\x9a\x95\x60\x89\xe6\x82\xcc\x8a\xc2\x8b\xab\x82\xf0\x8e\xa9\x93\xae\x8c\x9f\x8f\x6f\x82\xb5\x82\xdc\x82\xb9\x82\xf1\r\n";
extern const char g_RuntimeSaveErrorLog[] = "\x83\x74\x83\x40\x83\x43\x83\x8b\x82\xaa\x8f\x91\x82\xab\x8f\x6f\x82\xb9\x82\xdc\x82\xb9\x82\xf1 %s\r\n";
extern const char g_RuntimeSaveErrorNoticeLog[] = "\x83\x74\x83\x48\x83\x8b\x83\x5f\x82\xaa\x8f\x91\x8d\x9e\x82\xdd\x8b\xd6\x8e\x7e\x91\xae\x90\xab\x82\xc9"
    "\x82\xc8\x82\xc1\x82\xc4\x82\xa2\x82\xe9\x82\xa9\x81\x41\x83\x66\x83\x42\x83\x58\x83\x4e\x82\xaa\x82\xa2\x82\xc1\x82\xcf"
    "\x82\xa2\x82\xa2\x82\xc1\x82\xcf\x82\xa2\x82\xc9\x82\xc8\x82\xc1\x82\xc4\x82\xdc\x82\xb9\x82\xf1\x82\xa9\x81\x48\r\n";

int __stdcall LoadRuntimeConfiguration(MainRuntimeView *runtime)
{
    RuntimeConfigurationView &global = reinterpret_cast<RuntimeConfigurationView &>(g_MainRuntime);
    RuntimeConfigurationView &requested = *reinterpret_cast<RuntimeConfigurationView *>(runtime);
    ReplaySettingsSnapshotView &settings = global.settings;
    settings.Initialize();
    char path[4096];
    unsigned int size;
    strcpy(path, g_SaveWorkingDirectory);
    strcat(path, "th125.cfg");
    unsigned char *data = LoadResourceFile(path, &size, 1);
    if (!data)
    {
        AppendLog(&g_RuntimeLog.buffer, g_RuntimeConfigMissingLog);
    }
    else
    {
        memcpy(&settings, data, sizeof(settings));
        free(data);
        if (settings.value1a < 2 && settings.value1b < 3 && settings.value1c < 2 &&
            settings.value1d < 4 && settings.value1e < 3 && settings.value1f < 3 &&
            settings.value00 == 0x120501 && size == sizeof(settings))
        {
            g_JoystickBindings = settings.bindings;
            goto reportOptions;
        }
        AppendLog(&g_RuntimeLog.buffer, g_RuntimeConfigInvalidLog);
    }
    settings.Initialize();

reportOptions:
    requested.skipRefreshChange = 0;
    if (requested.settings.flags38 & 4)
        AppendLog(&g_RuntimeLog.buffer, g_RuntimeSuppressFogLog);
    if (requested.settings.flags38 & 1)
        AppendLog(&g_RuntimeLog.buffer, g_RuntimeReducedColorLog);
    if (requested.presentation.Windowed)
        AppendLog(&g_RuntimeLog.buffer, g_RuntimeWindowedLog);
    if (requested.settings.flags38 & 2)
        AppendLog(&g_RuntimeLog.buffer, g_RuntimeReferenceDeviceLog);
    if (requested.settings.flags38 & 8)
        AppendLog(&g_RuntimeLog.buffer, g_RuntimeAlternateInputLog);
    if (requested.settings.flags38 & 0x10)
        AppendLog(&g_RuntimeLog.buffer, g_RuntimeMemoryBgmLog);
    if (requested.settings.flags38 & 0x20)
    {
        AppendLog(&g_RuntimeLog.buffer, g_RuntimeDisableVsyncLog);
        global.skipRefreshChange = 1;
    }
    if (requested.settings.flags38 & 0x40)
        AppendLog(&g_RuntimeLog.buffer, g_RuntimeDisableTextDetectionLog);

    if (WriteWholeFile(path, &settings, sizeof(settings)) != 0)
    {
        AppendErrorLog(&g_RuntimeLog, g_RuntimeSaveErrorLog, "th125.cfg");
        AppendErrorLog(&g_RuntimeLog, g_RuntimeSaveErrorNoticeLog);
        return -1;
    }
    return 0;
}
