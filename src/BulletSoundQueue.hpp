#pragma once
#include <stddef.h>

struct BulletSoundMetadata
{
    unsigned short unknown000[5];
    short priority;
    unsigned int unknown00c[2];
};
struct BulletSoundVoiceView
{
    unsigned int unknown000;
    int priority;
    unsigned int unknown008[4];
};

// TH125's twelve pending channels and 69 metadata/voice records.
// The initializer and release loops independently establish the voice count.
struct BulletSoundPlayerView
{
    unsigned int unknown000[8];
    int sounds[12], counts[12];
    int pan[12][128];
    unsigned int unknown1880[66];
    BulletSoundVoiceView voices[69];
    void Play(int index);
};
extern BulletSoundPlayerView g_BulletSoundPlayer;
extern const BulletSoundMetadata g_BulletSoundMetadata[69];
void __stdcall PlayPositionedBulletSound(int index, float x);

typedef char BulletSoundMetadataSize[(sizeof(BulletSoundMetadata) == 20) ? 1 : -1];
typedef char BulletSoundVoiceSize[(sizeof(BulletSoundVoiceView) == 24) ? 1 : -1];
typedef char BulletSoundPanOffset[(offsetof(BulletSoundPlayerView, pan) == 0x80) ? 1 : -1];
typedef char BulletSoundVoicesOffset[(offsetof(BulletSoundPlayerView, voices) == 0x1988) ? 1 : -1];
typedef char BulletSoundQueueViewSize[(sizeof(BulletSoundPlayerView) == 0x2000) ? 1 : -1];
