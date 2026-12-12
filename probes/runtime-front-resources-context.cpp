#include "PlayerPhotoStorage.hpp"

int ReleaseRuntimeFrontResources();

extern "C" int __stdcall RuntimeFrontResourcesProbe(OwnedPlayerPhoto *photo)
{
    if (photo)
        delete photo;
    else
        CreatePlayerPhoto();
    return ReleaseRuntimeFrontResources();
}
