#include "BestShotData.hpp"
#include "AlignedChecksum.hpp"
#include "ReplayCompression.hpp"
#include "ByteCipher.hpp"
#include "SharedFile.hpp"
#include "SharedFileWrite.hpp"
#include <direct.h>
#include <stdio.h>
#include <stdlib.h>

void ScoreDataView::ReleaseBestShot(int character, int scene)
{
    int index = character * 140 + scene;
    if (bestShots[index].rawFileData) free(bestShots[index].rawFileData);
    bestShots[index].rawFileData = 0;
    if (bestShots[index].pixels) free(bestShots[index].pixels);
    bestShots[index].pixels = 0;
    bestShots[index].unknown0e5 = 0;
    bestShots[index].pendingSave = 0;
}

int SaveBestShotData()
{
    ScoreDataView *data = g_ScoreData;
    if (!data->fileHeader) return -1;
    _chdir(g_SaveWorkingDirectory);
    _mkdir("bestshot");
    if (g_SelectedScene && g_PhotoCamera)
    {
        int scene = g_SelectedScene->index;
        int character = g_ActiveCharacter;
        BestShotRecordView &shot = data->bestShots[character * 140 + scene];
        if (shot.pendingSave)
        {
            if (shot.photoIndex >= 0)
                CaptureBestShotPixels(shot.photoIndex, g_PhotoCamera);
            SceneScoreRecordView &current = g_ScoreData->scores[g_ActiveCharacter * 140 + g_CurrentScene];
            CapturedPhotoRecordView *captured = CapturedPhotoAt(g_PhotoCamera, shot.photoIndex);
            current.photoMetricC = captured->metricC;
            current.photoMetricA = captured->metricA;
            current.photoMetricB = captured->metricB;
            if (shot.photoIndex < 0 || !CapturedPhotoAt(g_PhotoCamera, shot.photoIndex)->hasPixels)
                FixBestShotEdges(shot.pixels, &shot, shot.width);
            shot.halfWidth = shot.width >> 1;
            shot.halfHeight = shot.height >> 1;
            SceneScoreRecordView &entry = data->scores[character * 140 + scene];
            entry.header.version = 0;
            entry.header.size = sizeof(entry);
            entry.header.magic = 0x4353;
            shot.checksum = 0;
            unsigned int checksum = SumAlignedWords(shot.componentCount * shot.width * shot.height, shot.pixels);
            checksum += SumAlignedWords(sizeof(shot.comment), shot.comment);
            checksum += SumAlignedWords(offsetof(BestShotRecordView, comment), &shot);
            shot.checksum = checksum;
            entry.bestShotChecksum = checksum;
            char path[256];
            if (!character)
            {
                if (g_SelectedScene->group == 12)
                    sprintf(path, "bestshot/bs_ex_%d.dat", g_SelectedScene->scene + 1);
                else if (g_SelectedScene->group == 13)
                    sprintf(path, "bestshot/bs_sp_%d.dat", g_SelectedScene->scene + 1);
                else
                    sprintf(path, "bestshot/bs_%.2d_%d.dat", g_SelectedScene->group + 1, g_SelectedScene->scene + 1);
            }
            else
            {
                if (g_SelectedScene->group == 12)
                    sprintf(path, "bestshot/bs2_ex_%d.dat", g_SelectedScene->scene + 1);
                else if (g_SelectedScene->group == 13)
                    sprintf(path, "bestshot/bs2_sp_%d.dat", g_SelectedScene->scene + 1);
                else
                    sprintf(path, "bestshot/bs2_%.2d_%d.dat", g_SelectedScene->group + 1, g_SelectedScene->scene + 1);
            }
            OpenSharedFileForWrite(path);
            WriteSharedFile(&shot, offsetof(BestShotRecordView, comment));
            WriteSharedFile(shot.comment, sizeof(shot.comment));
            int packedSize;
            unsigned char *packed = CompressReplayData(shot.pixels,
                shot.componentCount * shot.width * shot.height, &packedSize);
            WriteSharedFile(packed, packedSize);
            CloseSharedFileForWrite();
            shot.pendingSave = 0;
            free(packed);
            data->ReleaseBestShot(character, scene);
        }
    }

    unsigned char *raw = static_cast<unsigned char *>(malloc(0x200000));
    *reinterpret_cast<ScoreFileHeaderView *>(raw) = *data->fileHeader;
    unsigned int offset = sizeof(ScoreFileHeaderView);
    for (int character = 0; character < 2; ++character)
        for (unsigned int scene = 0; scene < 140; ++scene)
        {
            SceneScoreRecordView &entry = data->scores[character * 140 + scene];
            if (entry.header.magic == 0x4353)
            {
                entry.character = character;
                entry.sceneIndex = scene;
                entry.header.checksum = 0;
                entry.header.checksum = SumAlignedWords(sizeof(entry), &entry);
                *reinterpret_cast<SceneScoreRecordView *>(raw + offset) = entry;
                offset += sizeof(entry);
            }
        }
    data->profile.checksum = 0;
    data->profile.checksum = SumAlignedWords(sizeof(data->profile), &data->profile);
    *reinterpret_cast<ScoreProfileView *>(raw + offset) = data->profile;
    offset += sizeof(data->profile);
    data->fileHeader->uncompressedSize = offset - sizeof(ScoreFileHeaderView);
    unsigned char *packed = CompressReplayData(raw + sizeof(ScoreFileHeaderView),
        data->fileHeader->uncompressedSize, &data->fileHeader->compressedSize);
    data->fileHeader->fileSize = data->fileHeader->compressedSize + sizeof(ScoreFileHeaderView);
    GatherXorBlocks(packed, data->fileHeader->compressedSize, 0xac, 0x35, 0x10,
        data->fileHeader->compressedSize);
    if (OpenSharedFileForWrite("scoreth125.dat") != 0) return -1;
    WriteSharedFileInline(data->fileHeader, sizeof(ScoreFileHeaderView));
    WriteSharedFileInline(packed, data->fileHeader->compressedSize);
    CloseSharedFile();
    free(packed);
    free(raw);
    _chdir(g_ReturnWorkingDirectory);
    return 0;
}
