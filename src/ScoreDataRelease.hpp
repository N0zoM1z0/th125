#pragma once
#include "BestShotData.hpp"

// Release the two file buffers and every cached photograph without deleting
// the containing score-data object.
void __stdcall ReleaseScoreDataBuffers(ScoreDataView *data);

inline ScoreDataView::~ScoreDataView()
{
    ReleaseScoreDataBuffers(this);
}

void DestroyScoreData();
