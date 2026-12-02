#include "ScoreDataRelease.hpp"

extern "C" void __stdcall ScoreDataLifetimeProbe(ScoreDataView *data, int destroy)
{
    if (destroy)
        DestroyScoreData();
    else
        ReleaseScoreDataBuffers(data);
}
