#include "BgmBufferRebuild.hpp"

// IID_IDirectSoundNotify. This SDK subset does not supply dsound.h.
const GUID g_BgmNotifyInterface = {
    0xb0210783, 0x89cd, 0x11d0, {0xaf, 0x08, 0x00, 0xa0, 0xc9, 0x25, 0xcd, 0x16}
};

HRESULT __stdcall RebuildBgmBuffers(BgmFadePlayerView *player)
{
    player->playing = 0;
    for (unsigned int i = 0; i < player->bufferCount; ++i)
    {
        if (player->buffers[i])
        {
            reinterpret_cast<IUnknown *>(player->buffers[i])->Release();
            player->buffers[i] = 0;
        }
    }
    if (player->buffers)
    {
        delete[] player->buffers;
        player->buffers = 0;
    }

    BgmDirectSoundNotifyView *notify = 0;
    player->buffers = new BgmSoundBufferView *[player->bufferCount];
    BgmBufferResourcesView &resources = *reinterpret_cast<BgmBufferResourcesView *>(player);
    for (unsigned int i = 0; i < player->bufferCount; ++i)
    {
        if (FAILED((*resources.device)->CreateSoundBuffer(&resources.descriptor, &player->buffers[i], 0)))
            return E_FAIL;
        if (FAILED(reinterpret_cast<IUnknown *>(player->buffers[i])->QueryInterface(
            g_BgmNotifyInterface, reinterpret_cast<void **>(&notify))))
            return E_FAIL;

        BgmBufferNotification *positions = new BgmBufferNotification[16];
        if (!positions)
            return E_OUTOFMEMORY;
        for (unsigned int j = 0; j < 16; ++j)
        {
            positions[j].offset = player->segmentSize * (j + 1) - 1;
            positions[j].event = resources.notificationEvent;
        }

        if (FAILED(notify->SetNotificationPositions(16, positions)))
        {
            if (notify)
            {
                notify->Release();
                notify = 0;
            }
            delete[] positions;
            return E_FAIL;
        }
        if (notify)
        {
            notify->Release();
            notify = 0;
        }
        delete[] positions;
    }
    return S_OK;
}
