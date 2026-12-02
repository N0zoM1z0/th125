#pragma once
#include "BestShotData.hpp"

// Parse the retained score-file buffer and replace invalid headers as in
// TH125. The game assumes valid backing storage for the decoded record stream.
int __stdcall LoadScoreRecords(ScoreDataView *data);
