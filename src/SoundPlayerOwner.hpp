#pragma once
#include "BgmBufferRebuild.hpp"

class CSound
{
public:
    CSound(BgmSoundBufferView *const *initial, DWORD bytes, BgmStreamView *archive,
        unsigned int count);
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
    CStreamingSound(BgmSoundBufferView *buffer, DWORD bytes, BgmStreamView *archive,
        DWORD notifySize);
    ~CStreamingSound();

    DWORD lastPlayCursor, playedBytes, lockCursor;
    int draining;
    DWORD segmentSize;
    HANDLE notificationEvent;
    int pumping;
};

typedef char SoundBaseOwnerSize[(sizeof(CSound) == 0x60) ? 1 : -1];
typedef char SoundStreamingOwnerSize[(sizeof(CStreamingSound) == 0x7c) ? 1 : -1];
