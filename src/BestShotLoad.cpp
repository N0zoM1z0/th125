#include "BestShotData.hpp"
#include "AlignedChecksum.hpp"
#include "ResourceFile.hpp"
#include "FileSystem.hpp"
#include "Archive.hpp"
#include <direct.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int __stdcall LoadBestShotData(int group, int scene, int character)
{
    unsigned char *fileData, *cursor;
    unsigned int fileSize;
    char path[256];
    int sceneIndex = g_SceneGroups[group][scene].index;
    int slot = character * 140 + sceneIndex;
    ScoreDataView *data = g_ScoreData;
    if (!data->scores[slot].capturedAt) return -1;
    _chdir(g_SaveWorkingDirectory);
    data->ReleaseBestShot(character, sceneIndex);
    if (!character)
    {
        if (group == 12)
            sprintf(path, "bestshot/bs_ex_%d.dat", scene + 1);
        else if (group == 13)
            sprintf(path, "bestshot/bs_sp_%d.dat", scene + 1);
        else
            sprintf(path, "bestshot/bs_%.2d_%d.dat", group + 1, scene + 1);
    }
    else
    {
        if (group == 12)
            sprintf(path, "bestshot/bs2_ex_%d.dat", scene + 1);
        else if (group == 13)
            sprintf(path, "bestshot/bs2_sp_%d.dat", scene + 1);
        else
            sprintf(path, "bestshot/bs2_%.2d_%d.dat", group + 1, scene + 1);
    }
    if (!FileExists(path))
    {
        data->scores[slot].photoMetricC = 0;
        data->scores[slot].capturedAt = 0;
        goto failed;
    }

    fileData = LoadResourceFile(path, &fileSize, 1);
    data->bestShots[slot].rawFileData = fileData;
    if (fileData)
    {
        cursor = fileData;
        memcpy(&data->bestShots[slot].header, cursor, sizeof(PhotoFileHeaderView));
        cursor += sizeof(PhotoFileHeaderView);
        data->bestShots[slot].pixels = static_cast<unsigned char *>(malloc(
            data->bestShots[slot].header.height * data->bestShots[slot].header.width *
            data->bestShots[slot].header.bytesPerPixel));
        memcpy(data->bestShots[slot].comment, cursor,
            sizeof(data->bestShots[slot].comment));
        cursor += sizeof(data->bestShots[slot].comment);
        DecompressArchiveData(data->bestShots[slot].header.height * data->bestShots[slot].header.width *
            data->bestShots[slot].header.bytesPerPixel,
            cursor,
            fileSize - offsetof(BestShotRecordView, pendingSave), data->bestShots[slot].pixels);
        if (data->bestShots[slot].header.formatCode == 5)
        {
            unsigned int checksum = data->bestShots[slot].header.checksum;
            unsigned int actual = SumAlignedWords(
                data->bestShots[slot].header.height * data->bestShots[slot].header.width *
                    data->bestShots[slot].header.bytesPerPixel, data->bestShots[slot].pixels);
            actual -= checksum;
            actual += SumAlignedWords(sizeof(data->bestShots[slot].comment), data->bestShots[slot].comment);
            actual += SumAlignedWords(sizeof(PhotoFileHeaderView), &data->bestShots[slot].header);
            if (checksum == actual && checksum == data->scores[slot].bestShotChecksum)
            {
                data->bestShots[slot].pixelsValidated = 1;
                _chdir(g_ReturnWorkingDirectory);
                return 0;
            }
        }
    }
    data->bestShots[slot].pixelsValidated = 0;
failed:
    _chdir(g_ReturnWorkingDirectory);
    return -1;
}
