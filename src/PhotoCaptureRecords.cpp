#include "PhotoCaptureRecords.hpp"
#include "BestShotData.hpp"
#include "GameState.hpp"
#include "RuntimeFrameTiming.hpp"

namespace
{
struct PhotoGameScoreView
{
    unsigned int unknown000;
    int score;
};
}

void __stdcall AddPhotoScore(int points)
{
    PhotoGameScoreView &game = reinterpret_cast<PhotoGameScoreView &>(g_GameState);
    game.score = static_cast<int>(static_cast<unsigned int>(game.score) + points);
    if (game.score >= 1000000000)
        game.score = 999999999;
}

SceneScoreRecordView *CurrentPhotoSceneScore()
{
    return &g_ScoreData->scores[g_GameState.playerCharacter * 140 + g_GameState.currentSceneIndex];
}

BestShotRecordView *CurrentBestShot()
{
    return &g_ScoreData->bestShots[g_GameState.playerCharacter * 140 + g_GameState.currentSceneIndex];
}

float CurrentPhotoQuality()
{
    const float elapsed = static_cast<float>(g_RuntimeFrameTiming->elapsed / g_RuntimeFrameTiming->limit);
    return static_cast<float>(100.0 - elapsed * 100.0);
}
