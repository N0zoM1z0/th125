#pragma once
#include "BgmBufferRebuild.hpp"

class CSound
{
public:
    virtual ~CSound();

    BgmSoundBufferView **buffers;
    DWORD bufferSize;
    BgmStreamView *stream;
    unsigned int bufferCount;
    int fadeRemaining, fadeLength, fadeMode;
    DWORD playPriority, playFlags;
    unsigned int unknown028, unknown02c;
    int playing, resumePending;
    BgmBufferDescriptor descriptor;
    BgmDirectSoundView **device;
};

class CStreamingSound : public CSound
{
public:
    ~CStreamingSound();

    DWORD lastPlayCursor, playedBytes, lockCursor;
    int draining;
    DWORD segmentSize;
    HANDLE notificationEvent;
    int pumping;
};

typedef char SoundBaseOwnerSize[(sizeof(CSound) == 0x60) ? 1 : -1];
typedef char SoundStreamingOwnerSize[(sizeof(CStreamingSound) == 0x7c) ? 1 : -1];
