#include "SoundEffectInit.hpp"
#include "BgmMemoryPlayer.hpp"
#include <mmreg.h>
#include <string.h>

// IDirectSoundBuffer prefix through SetFormat; this SDK subset lacks dsound.h.
struct SoundPrimaryBuffer : IUnknown
{
    virtual HRESULT __stdcall GetCaps(struct _DSBCAPS *) = 0;
    virtual HRESULT __stdcall GetCurrentPosition(DWORD *, DWORD *) = 0;
    virtual HRESULT __stdcall GetFormat(WAVEFORMATEX *, DWORD, DWORD *) = 0;
    virtual HRESULT __stdcall GetVolume(LONG *) = 0;
    virtual HRESULT __stdcall GetPan(LONG *) = 0;
    virtual HRESULT __stdcall GetFrequency(DWORD *) = 0;
    virtual HRESULT __stdcall GetStatus(DWORD *) = 0;
    virtual HRESULT __stdcall Initialize(BgmDirectSoundView *, const BgmBufferDescriptor *) = 0;
    virtual HRESULT __stdcall Lock(DWORD, DWORD, void **, DWORD *, void **, DWORD *, DWORD) = 0;
    virtual HRESULT __stdcall Play(DWORD, DWORD, DWORD) = 0;
    virtual HRESULT __stdcall SetCurrentPosition(DWORD) = 0;
    virtual HRESULT __stdcall SetFormat(const WAVEFORMATEX *) = 0;
};

HRESULT __stdcall SetPrimaryAudioFormat(BgmSoundDevice *owner)
{
    BgmSoundBufferView *primary = 0;
    if (!owner->directSound) return CO_E_NOTINITIALIZED;

    BgmBufferDescriptor descriptor;
    memset(&descriptor, 0, sizeof(descriptor));
    descriptor.size = sizeof(descriptor);
    descriptor.flags = 1;
    descriptor.bytes = 0;
    descriptor.format = 0;
    HRESULT result = owner->directSound->CreateSoundBuffer(&descriptor, &primary, 0);
    if (FAILED(result)) return result;

    WAVEFORMATEX format;
    memset(&format, 0, sizeof(format));
    format.wFormatTag = WAVE_FORMAT_PCM;
    format.nChannels = 2;
    format.nSamplesPerSec = 44100;
    format.wBitsPerSample = 16;
    format.nBlockAlign = format.nChannels * (format.wBitsPerSample / 8);
    format.nAvgBytesPerSec = format.nSamplesPerSec * format.nBlockAlign;
    result = reinterpret_cast<SoundPrimaryBuffer *>(primary)->SetFormat(&format);
    if (FAILED(result)) return result;
    if (primary) reinterpret_cast<IUnknown *>(primary)->Release();
    return S_OK;
}
