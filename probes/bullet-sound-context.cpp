// Diagnostic context with a real receiver; not executable game startup.
#include "BulletSoundQueue.hpp"
extern "C" void __stdcall BulletSoundProbe(BulletSoundPlayerView *player,
    int index, float x)
{
    player->Play(index);
    PlayPositionedBulletSound(index, x);
}
