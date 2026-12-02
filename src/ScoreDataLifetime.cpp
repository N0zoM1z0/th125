#include "ScoreDataRelease.hpp"

void DestroyScoreData()
{
    if (g_ScoreData)
        delete g_ScoreData;
    g_ScoreData = 0;
}
