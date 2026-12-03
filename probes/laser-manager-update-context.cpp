#include "LaserManagerUpdate.hpp"

typedef int (__fastcall *LaserManagerCallback)(void *);
LaserManagerCallback volatile g_LaserManagerProbeCallbacks[] = {
    LaserManagerTickCallback, LaserManagerDrawCallback
};

extern "C" int __stdcall LaserManagerUpdateProbe(void *manager, unsigned int draw)
{
    return g_LaserManagerProbeCallbacks[draw != 0](manager);
}
