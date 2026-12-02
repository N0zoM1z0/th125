#include "ScoreDataConstruct.hpp"
#include "ScoreRecordLoad.hpp"

extern "C" int __stdcall ScoreDataConstructProbe(ScoreDataView *data, int parse)
{
    if (parse)
        return LoadScoreRecords(data);
    CreateScoreData();
    return 0;
}
