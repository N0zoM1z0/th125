#pragma once

struct BestShotRecordView;
struct SceneScoreRecordView;

void __stdcall AddPhotoScore(int points);
SceneScoreRecordView *CurrentPhotoSceneScore();
BestShotRecordView *CurrentBestShot();
float CurrentPhotoQuality();
