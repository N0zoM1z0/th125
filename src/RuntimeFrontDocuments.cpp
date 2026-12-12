#include "RuntimeFront.hpp"
#include "AnimationDocumentLifetime.hpp"
#include "PlayerPhotoStorage.hpp"
#include "ErrorLog.hpp"

extern const char g_LaserAnimationFile[], g_LaserAnimationLoadError[];
extern const char g_RuntimeFrontAnimationFile[] = "front.anm";
extern const char g_RuntimeFrontAnimationError[] =
    "\x89\xe6\x96\xca\x8d\x5c\x90\xac\x83\x66\x81\x5b\x83\x5e\x82\xaa\x8c\xa9\x82\xc2\x82\xa9\x82\xe8\x82\xdc\x82\xb9\x82\xf1\x81\x42\x83\x66\x81\x5b\x83\x5e\x82\xaa\x89\xf3\x82\xea\x82\xc4\x82\xa2\x82\xdc\x82\xb7\x0d\x0a";

int LoadRuntimeFrontDocuments()
{
    if (!LoadAnimationDocumentSlot(5, g_RuntimeFrontAnimationFile))
    {
        AppendLog(&g_RuntimeLog.buffer, g_RuntimeFrontAnimationError);
        return -1;
    }
    if (!LoadAnimationDocumentSlot(6, g_LaserAnimationFile))
    {
        AppendLog(&g_RuntimeLog.buffer, g_LaserAnimationLoadError);
        return -1;
    }
    CreatePlayerPhoto();
    return 0;
}
