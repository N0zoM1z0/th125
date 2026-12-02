#include "BulletSoundQueue.hpp"

static __forceinline void QueueBulletSound(BulletSoundPlayerView *player,
    int index, int position, int priority)
{
    int channel;
    for (channel = 0; channel < 12; ++channel)
    {
        if (player->sounds[channel] < 0) break;
        if (player->sounds[channel] == index)
        {
            if (player->counts[channel] < 128)
            {
                player->pan[channel][player->counts[channel]] = position;
                ++player->counts[channel];
            }
            return;
        }
    }
    if (channel < 12)
    {
        player->sounds[channel] = index;
        player->pan[channel][0] = position;
        ++player->counts[channel];
        player->voices[index].priority = priority;
    }
}

void BulletSoundPlayerView::Play(int index)
{
    int priority = g_BulletSoundMetadata[index].priority;
    QueueBulletSound(this, index, 0, priority);
}

void __stdcall PlayPositionedBulletSound(int index, float x)
{
    int priority = g_BulletSoundMetadata[index].priority;
    int position = static_cast<int>(x * 1000.0 / 192.0);
    QueueBulletSound(&g_BulletSoundPlayer, index, position, priority);
}
