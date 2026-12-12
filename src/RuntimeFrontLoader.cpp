#include "RuntimeFront.hpp"
#include "RuntimeSceneState.hpp"
#include "DebugTextOwnership.hpp"
#include "AnimationDocumentLifetime.hpp"
#include "SoundEffectInit.hpp"
#include "BgmTrackPrepare.hpp"
#include "ResourceFile.hpp"
#include "ErrorLog.hpp"
#include "FileSystem.hpp"
#include "ScoreDataConstruct.hpp"
#include <string.h>

int __stdcall ResetSoundManagerEffects(SoundEffectInitView *self);
int __stdcall PrepareRuntimeMusicArchive(BgmTrackDeviceView *self, const char *path);

extern const char g_RuntimeFrontSignature[] = "sig.anm";
extern const char g_RuntimeFrontText[] = "text.anm";
extern const char g_RuntimeFrontMusicFormat[] = "../../bgm/thbgm.fmt";
extern const char g_RuntimeFrontMusicArchive[] = "thbgm.dat";
extern const char g_RuntimeFrontTextError[] =
    "\x65\x72\x72\x6f\x72\x20\x3a\x20\x95\xb6\x8e\x9a\x82\xcc\x8f\x89\x8a\xfa\x89\xbb\x82\xc9\x8e\xb8\x94\x73\x82\xb5\x82\xdc\x82\xb5\x82\xbd\x0d\x0a";
extern const char g_RuntimeFrontMusicError[] =
    "\x65\x72\x72\x6f\x72\x20\x3a\x20\x42\x47\x4d\x20\x82\xcc\x8f\x89\x8a\xfa\x89\xbb\x82\xc9\x8e\xb8\x94\x73\x82\xb5\x82\xdc\x82\xb5\x82\xbd\x0d\x0a";

namespace
{
struct RuntimeFrontDocumentView
{
    unsigned char unknown000[0x588];
    AnimationDocumentView *document;
};
}

unsigned int LoadRuntimeFrontResources()
{
    RuntimeFrontView *front = g_RuntimeFront;
    front->animation = LoadAnimationDocumentSlot(1, g_RuntimeFrontSignature);
    if (!front->animation) goto failed;
    front->drawTask->flags.value |= 2;
    front->animationState = 1;
    {
        DebugTextOwnedStorage *text = new DebugTextOwnedStorage;
        if (InitializeDebugTextManager(reinterpret_cast<DebugTextManagerView *>(text)))
        {
            delete text;
            text = 0;
        }
        if (!text)
        {
            AppendLog(&g_RuntimeLog.buffer, g_RuntimeFrontTextError);
            goto failed;
        }
    }
    front->overlayState = 1;
    reinterpret_cast<RuntimeFrontDocumentView &>(g_MainRuntime).document =
        LoadAnimationDocumentSlot(0, g_RuntimeFrontText);
    if (!reinterpret_cast<RuntimeFrontDocumentView &>(g_MainRuntime).document)
        goto failed;
    {
        BgmTrackDeviceView &music = reinterpret_cast<BgmTrackDeviceView &>(g_BulletSoundPlayer);
        music.tracks = reinterpret_cast<const BgmTrackView *>(
            LoadResourceFile(g_RuntimeFrontMusicFormat, 0, 0));
        if (!music.tracks)
            AppendLog(&g_RuntimeLog.buffer, g_RuntimeFrontMusicError);
        ResetSoundManagerEffects(reinterpret_cast<SoundEffectInitView *>(&g_BulletSoundPlayer));
        if (FileExists(g_RuntimeFrontMusicArchive))
        {
            if (!(reinterpret_cast<unsigned char *>(&g_MainRuntime)[0x200] & 0x10))
                PrepareRuntimeMusicArchive(&music, g_RuntimeFrontMusicArchive);
            else
                memcpy(music.archivePath, g_RuntimeFrontMusicArchive, sizeof(g_RuntimeFrontMusicArchive));
        }
    }
    LoadRuntimeFrontDocuments();
    front->tickTask->flags.value |= 2;
    CreateScoreData();
    return 0;
failed:
    RuntimeSceneState(&g_MainRuntime).next = 3;
    front->tickTask->flags.value |= 2;
    return 0;
}
