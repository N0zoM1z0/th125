#include "ScoreDataConstruct.hpp"
#include "ScoreRecordLoad.hpp"
#include "ResourceFile.hpp"
#include <string.h>

ScoreDataView::ScoreDataView()
{
    unsigned int size;
    char path[4096];
    memset(this, 0, sizeof(*this));
    strcpy(path, g_SaveWorkingDirectory);
    strcat(path, "scoreth125.dat");
    fileHeader = reinterpret_cast<ScoreFileHeaderView *>(LoadResourceFile(path, &size, 1));
    profile.magic = 0x5453;
    profile.version = 1;
    profile.size = sizeof(profile);
    strcpy(profile.initialName, "        ");
    profile.flags &= ~7u;
    profile.unknown04c = 0;
    profile.unknown050 = 0;
    LoadScoreRecords(this);
}

void CreateScoreData()
{
    g_ScoreData = new ScoreDataView;
}
