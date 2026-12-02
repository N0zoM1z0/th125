#include "ScoreDataRelease.hpp"

extern "C" void __stdcall ScoreReleaseProbe(ScoreDataView *data)
{
    ReleaseScoreDataBuffers(data);
}
