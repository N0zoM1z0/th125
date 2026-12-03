#include "BgmPlayback.hpp"
#include <stdlib.h>

// IDirectSoundBuffer prefix through GetStatus; this SDK lacks dsound.h.
struct _DSBCAPS;
struct tWAVEFORMATEX;
struct BgmSoundBufferStatus : IUnknown
{
    virtual HRESULT __stdcall GetCaps(_DSBCAPS *) = 0;
    virtual HRESULT __stdcall GetCurrentPosition(DWORD *, DWORD *) = 0;
    virtual HRESULT __stdcall GetFormat(tWAVEFORMATEX *, DWORD, DWORD *) = 0;
    virtual HRESULT __stdcall GetVolume(LONG *) = 0;
    virtual HRESULT __stdcall GetPan(LONG *) = 0;
    virtual HRESULT __stdcall GetFrequency(DWORD *) = 0;
    virtual HRESULT __stdcall GetStatus(DWORD *) = 0;
};

HRESULT __stdcall RefillBgmBuffer(BgmFadePlayerView *player, BgmSoundBufferView *buffer, int repeat);

HRESULT __stdcall RestoreBgmBuffer(BgmSoundBufferView *buffer, int *restored)
{
    if (restored) *restored = 0;
    DWORD status;
    HRESULT result = buffer->vtable->getStatus(buffer, &status);
    if (FAILED(result)) return result;
    if (status & 2)
    {
        do
        {
            if (buffer->vtable->restore(buffer) == static_cast<HRESULT>(0x88780096u))
                Sleep(10);
        } while (buffer->vtable->restore(buffer) != S_OK);
        if (restored) *restored = 1;
        return S_OK;
    }
    return S_FALSE;
}

BgmSoundBufferView *__stdcall FindIdleBgmBuffer(BgmFadePlayerView *player)
{
    if (!player->buffers) return 0;
    unsigned int i = 0;
    for (; i < player->bufferCount; ++i)
    {
        if (player->buffers[i])
        {
            DWORD status = 0;
            reinterpret_cast<BgmSoundBufferStatus *>(player->buffers[i])->GetStatus(&status);
            if (!(status & 1)) break;
        }
    }
    if (i != player->bufferCount) return player->buffers[i];
    unsigned int random = static_cast<unsigned int>(rand()) % player->bufferCount;
    return player->buffers[random];
}

HRESULT __stdcall RewindBgmBuffers(BgmFadePlayerView *player)
{
    if (!player->buffers) return CO_E_NOTINITIALIZED;
    HRESULT result = 0;
    for (unsigned int i = 0; i < player->bufferCount; ++i)
    {
        BgmSoundBufferView *buffer = player->buffers[i];
        result |= buffer->vtable->setCurrentPosition(buffer, 0);
    }
    return result;
}

HRESULT __stdcall PlayBgmLooped(BgmFadePlayerView *player)
{
    if (!player->buffers) return CO_E_NOTINITIALIZED;
    BgmSoundBufferView *buffer = FindIdleBgmBuffer(player);
    if (!buffer) return E_FAIL;
    int restored;
    HRESULT result = RestoreBgmBuffer(buffer, &restored);
    if (FAILED(result)) return result;
    if (restored)
    {
        result = RefillBgmBuffer(player, buffer, 0);
        if (FAILED(result)) return result;
        RewindBgmBuffers(player);
    }
    player->fadeMode = 0;
    player->fadeRemaining = 0;
    player->fadeLength = 0;
    SetBgmFadeVolume(player, 0);
    player->playing = 1;
    player->unknown020 = 0;
    player->loopPlayback = 1;
    player->unknown02c = 0;
    return buffer->vtable->play(buffer, 0, 0, 1);
}
