#include "BestShotData.hpp"
#include "ScenePreview.hpp"

BestShotRecordView *__stdcall GetBestShotRecord(int character, int scene)
{
    return &g_ScoreData->bestShots[character * 140 + scene];
}
