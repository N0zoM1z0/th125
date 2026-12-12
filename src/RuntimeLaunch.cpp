#include "RuntimeFramePacing.hpp"
#include "ResourceFile.hpp"
#include <shlobj.h>
#include <stdlib.h>
#include <string.h>

int __stdcall FileExists(const char *path);
void __cdecl TraceRuntime(const char *format, ...);
extern HANDLE g_RuntimeInstanceMutex;
extern RuntimeFramePacingView g_RuntimePacing;

namespace
{
struct RuntimeLaunchPathView
{
    unsigned char unknown000[0x28];
    unsigned char alternatePath;
};

struct RuntimeExecutableChecksumView
{
    unsigned char unknown000[0x998];
    unsigned int checksum, size;
};
typedef char RuntimeExecutableSizeOffset[(offsetof(RuntimeExecutableChecksumView, size) == 0x99c) ? 1 : -1];
}

int __stdcall ResolveRuntimeShortcut(const char *path, char *destination)
{
    IShellLinkA *shortcut;
    int result;
    if (!destination)
        result = 0;
    else
    {
        int resolved = 0;
        CoInitialize(0);
        if (SUCCEEDED(CoCreateInstance(CLSID_ShellLink, 0, CLSCTX_INPROC_SERVER, IID_IShellLinkA,
            reinterpret_cast<void **>(&shortcut))))
        {
            IPersistFile *file;
            if (SUCCEEDED(shortcut->QueryInterface(IID_IPersistFile, reinterpret_cast<void **>(&file))))
            {
                int capacity = MAX_PATH;
                wchar_t *widePath = new wchar_t[capacity];
                MultiByteToWideChar(CP_ACP, 0, path, -1, widePath, MAX_PATH);
                WIN32_FIND_DATAA found;
                if (SUCCEEDED(file->Load(widePath, STGM_READ)) &&
                    SUCCEEDED(shortcut->GetPath(destination, MAX_PATH, &found, 0)))
                    resolved = 1;
                delete[] widePath;
                file->Release();
            }
            shortcut->Release();
        }
        CoUninitialize();
        result = resolved;
    }
    return result;
}

int CheckRuntimeLaunch()
{
    STARTUPINFOA startup;
    char title[MAX_PATH + 1], executable[MAX_PATH + 1];
    startup.cb = sizeof(startup);
    memset(&startup.lpReserved, 0, sizeof(startup) - sizeof(startup.cb));
    GetModuleFileNameA(0, executable, sizeof(executable));
    GetConsoleTitleA(title, sizeof(title));
    GetStartupInfoA(&startup);
    if (startup.lpTitle)
    {
        char *extension = strrchr(startup.lpTitle, '.');
        if (FileExists(startup.lpTitle) && extension)
        {
            if (_stricmp(extension, ".lnk") == 0)
            {
                do
                {
                    ResolveRuntimeShortcut(startup.lpTitle, title);
                } while (_stricmp(strrchr(title, '.'), ".lnk") == 0);
            }
            else
            {
                strcpy(title, startup.lpTitle);
            }
            if (strcmp(executable, title) != 0)
                reinterpret_cast<RuntimeLaunchPathView &>(g_RuntimePacing).alternatePath = 1;
        }
        g_MainRuntime.flags &= ~0x40;
    }
    else
    {
        g_MainRuntime.flags |= 0x40;
    }
    return g_RuntimeInstanceMutex != 0 ? 0 : -1;
}

int ComputeRuntimeExecutableChecksum()
{
    char executable[MAX_PATH + 1];
    if (GetModuleFileNameA(0, executable, sizeof(executable)))
    {
        unsigned int sum = 0;
        unsigned int size;
        unsigned int *word = reinterpret_cast<unsigned int *>(LoadResourceFile(executable, &size, 1));
        // Keep the allocation base separate from the advancing checksum cursor.
        unsigned int *volatile allocation = word;
        if (!word)
            return -1;
        int count = static_cast<int>(size) / 4 - 1;
        for (int i = 0; i < count; ++i, ++word)
            sum += *word;
        TraceRuntime("main sum %d\r\n", sum);
        free(allocation);
        RuntimeExecutableChecksumView &runtime = reinterpret_cast<RuntimeExecutableChecksumView &>(g_MainRuntime);
        runtime.size = size;
        runtime.checksum = sum;
        return static_cast<int>(sum);
    }
    return -1;
}
