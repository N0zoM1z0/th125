#include "ScoreRecordLoad.hpp"

extern "C" int __stdcall ScoreRecordLoadProbe(ScoreDataView *data)
{
    return LoadScoreRecords(data);
}
