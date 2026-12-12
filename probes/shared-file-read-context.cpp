#include "SharedFile.hpp"
unsigned char *__stdcall ReadSharedReplayBytes(unsigned int size);
extern "C" unsigned char *__stdcall SharedFileReadProbe(unsigned int size)
{
    unsigned char *data = ReadSharedReplayBytes(size);
    CloseSharedFile();
    return data;
}
