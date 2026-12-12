#include "MainRuntime.hpp"
#include "Archive.hpp"
#include "PbgResourceSession.hpp"
#include "ResourceFile.hpp"
#include "ErrorLog.hpp"
#include <stdio.h>

extern const char g_RuntimeArchiveFilename[] = "th125.dat";
extern const char g_RuntimeVersionFilenameFormat[] = "th125_%.4x%c.ver";
extern const char g_RuntimeVersionMismatchError[] = "error : \x83\x66\x81\x5b\x83\x5e\x82\xcc\x83\x6f\x81\x5b\x83\x57\x83\x87\x83\x93\x82\xaa\x88\xe1\x82\xa2\x82\xdc\x82\xb7\r\n";
extern const char g_RuntimeArchiveMissingError[] = "error : \x83\x66\x81\x5b\x83\x5e\x83\x74\x83\x40\x83\x43\x83\x8b\x82\xaa\x91\xb6\x8d\xdd\x82\xb5\x82\xdc\x82\xb9\x82\xf1\r\n";

namespace
{
struct RuntimeVersionDataView
{
    unsigned char unknown000[0x9a0];
    unsigned int size;
    unsigned char *data;
};
typedef char VersionDataOffset[(offsetof(RuntimeVersionDataView, data) == 0x9a4) ? 1 : -1];
}

int LoadRuntimeVersionData()
{
    RuntimeVersionDataView &state = *reinterpret_cast<RuntimeVersionDataView *>(&g_MainRuntime);
    if (OpenPbgFileSession(reinterpret_cast<PbgResourceSessionView *>(&g_GameArchive), g_RuntimeArchiveFilename))
    {
        char filename[128];
        unsigned int size;
        sprintf(filename, g_RuntimeVersionFilenameFormat, 0x100, 'a');
        state.data = LoadResourceFile(filename, &size, 0);
        state.size = size;
        if (!state.data)
            AppendErrorLog(&g_RuntimeLog, g_RuntimeVersionMismatchError);
        else return 0;
    }
    else AppendErrorLog(&g_RuntimeLog, g_RuntimeArchiveMissingError);
    return -1;
}
