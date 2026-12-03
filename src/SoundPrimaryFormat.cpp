#include "SoundEffectInit.hpp"
#include "BgmMemoryPlayer.hpp"
#include <mmreg.h>
#include <string.h>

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
    typedef HRESULT (__stdcall *SetFormat)(BgmSoundBufferView *, const WAVEFORMATEX *);
    result = reinterpret_cast<SetFormat>(primary->vtable->setFormat)(primary, &format);
    if (FAILED(result)) return result;
    if (primary) reinterpret_cast<IUnknown *>(primary)->Release();
    return S_OK;
}
