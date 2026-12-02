#include "ScoreDataRelease.hpp"
#include <stdlib.h>

void __stdcall ReleaseScoreDataBuffers(ScoreDataView *data)
{
    if (data->fileHeader)
        free(data->fileHeader);
    if (data->decompressedData)
        free(data->decompressedData);
    for (int character = 0; character < 2; ++character)
        for (int scene = 0; scene < 140; ++scene)
        {
            BestShotRecordView &record = data->bestShots[character * 140 + scene];
            if (record.rawFileData)
                free(record.rawFileData);
            record.rawFileData = 0;
            if (record.pixels)
                free(record.pixels);
            record.pixels = 0;
            record.pixelsValidated = 0;
            record.pendingSave = 0;
        }
}
