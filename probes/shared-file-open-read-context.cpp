#include "SharedFile.hpp"

unsigned char *__stdcall ReadSharedReplayBytes(unsigned int size);

extern "C" unsigned char *__stdcall OpenSharedFileReadProbe(const char *name, unsigned int size)
{
    if (OpenSharedFileForRead(name)) return 0;
    unsigned char *data = ReadSharedReplayBytes(size);
    CloseSharedFile();
    return data;
}
