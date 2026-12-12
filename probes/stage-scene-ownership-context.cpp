#include "StageSceneOwnership.hpp"

extern "C" StageSceneOwnedStorage *__stdcall StageSceneOwnershipProbe(
    StageSceneOwnedStorage *old, const char *filename)
{
    delete old;
    return CreateStageSceneStorage(filename);
}
