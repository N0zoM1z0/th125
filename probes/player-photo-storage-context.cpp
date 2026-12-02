#include "PlayerPhotoStorage.hpp"
extern "C" OwnedPlayerPhoto *(__cdecl *g_PlayerPhotoStorageEntry)()=CreatePlayerPhoto;
extern "C" void __stdcall PlayerPhotoStorageProbe(OwnedPlayerPhoto *photo)
{
    if (photo) delete photo;
    else CreatePlayerPhoto();
}
