#include "BulletSoundQueue.hpp"
#include "ErrorLog.hpp"
#include "ResourceFile.hpp"
#include "SoundEffectLoad.hpp"

// File slots are indexed by the sample ID, not by the voice index.
extern const char *const g_SoundEffectSamplePaths[58] = {
    "se_plst00.wav", "se_enep00.wav", "se_pldead00.wav", "se_power0.wav",
    "se_power1.wav", "se_tan00.wav", "se_tan01.wav", "se_tan02.wav",
    "se_ok00.wav", "se_cancel00.wav", "se_select00.wav", "se_gun00.wav",
    "se_cat00.wav", "se_lazer00.wav", "se_lazer01.wav", "se_enep01.wav",
    "se_damage00.wav", "se_item00.wav", "se_item01.wav", "se_kira00.wav",
    "se_kira01.wav", "se_kira02.wav", "se_timeout.wav", "se_graze.wav",
    "se_powerup.wav", "se_pause.wav", "se_cardget.wav", "se_option.wav",
    "se_damage01.wav", "se_timeout2.wav", "se_invalid.wav", "se_slash.wav",
    "se_ch00.wav", "se_ch01.wav", "se_extend.wav", "se_cardget.wav",
    "se_nep00.wav", "se_bonus.wav", "se_bonus2.wav", "se_enep02.wav",
    "se_ufo.wav", "se_lazer02.wav", "se_changeitem.wav", "se_ufoalert.wav",
    "se_piyo.wav", "se_nodamage.wav", "se_boon00.wav", "se_don00.wav",
    "se_boon01.wav", "se_shutter.wav", "se_focus.wav", "se_nice.wav",
    "se_focusin.wav", "se_focusfix.wav", "se_focusfix2.wav", "se_focusrot.wav",
    "se_ch02.wav", "se_cat01.wav"
};

namespace
{
struct SoundEffectSampleStorageView
{
    unsigned char unknown000[0x2000];
    unsigned char *samples[58];
};

const char kSampleReadError[] = "error : Sound \x83t\x83@\x83\x43\x83\x8b\x82\xaa\x93\xc7\x82\xdd\x8d\x9e\x82\xdf\x82\xc8\x82\xa2"
    " \x83\x66\x81[\x83\x5e\x82\xf0\x8am\x94\x46 %s\r\n";
}

void LoadSoundEffectSamples()
{
    SoundEffectSampleStorageView &sound = reinterpret_cast<SoundEffectSampleStorageView &>(g_BulletSoundPlayer);
    for (int i = 0; i < 58; ++i)
    {
        if (g_SoundEffectLoadState == 2)
            return;
        sound.samples[i] = LoadResourceFile(g_SoundEffectSamplePaths[i], 0, 0);
        if (!sound.samples[i])
        {
            AppendLog(&g_RuntimeLog.buffer, kSampleReadError, g_SoundEffectSamplePaths[i]);
            return;
        }
    }
    while (!g_SoundEffectLoadState)
        Sleep(1);
}
