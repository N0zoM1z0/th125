#include "BestShotData.hpp"
#include "GameState.hpp"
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
    bestShots[index].pixelsValidated = 0;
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
        int character = g_GameState.playerCharacter;
        int slot = character * 140 + scene;
        if (data->bestShots[slot].pendingSave)
        {
            if (data->bestShots[slot].photoIndex >= 0)
                CaptureBestShotPixels(data->bestShots[slot].photoIndex, g_PhotoCamera);
            g_ScoreData->scores[g_GameState.playerCharacter * 140 + g_GameState.currentSceneIndex].photoMetricC =
                CapturedPhotoAt(g_PhotoCamera, data->bestShots[slot].photoIndex)->header.metricC;
            g_ScoreData->scores[g_GameState.playerCharacter * 140 + g_GameState.currentSceneIndex].capturedAt =
                CapturedPhotoAt(g_PhotoCamera, data->bestShots[slot].photoIndex)->header.capturedAt;
            if (data->bestShots[slot].photoIndex < 0 || !CapturedPhotoAt(g_PhotoCamera, data->bestShots[slot].photoIndex)->hasPixels)
            {
                BestShotRecordView *record = &data->bestShots[slot];
                FixBestShotEdges(record->pixels, &record->header, record->header.width);
            }
            PhotoFileHeaderView *header = &data->bestShots[slot].header;
            header->halfWidth = header->width >> 1;
            header->halfHeight = header->height >> 1;
            // The score header is stamped magic-first through a local entry pointer,
            // exactly as TH095's best-shot writer does.
            SceneScoreRecordView *score = &data->scores[slot];
            score->header.magic = 0x4353;
            score->header.version = 0;
            score->header.size = sizeof(SceneScoreRecordView);
            data->bestShots[slot].header.checksum = 0;
            data->scores[slot].bestShotChecksum = data->bestShots[slot].header.checksum =
                SumAlignedWords(header, offsetof(BestShotRecordView, comment)) +
                SumAlignedWords(data->bestShots[slot].comment, sizeof(data->bestShots[slot].comment)) +
                SumAlignedWords(data->bestShots[slot].pixels, data->bestShots[slot].header.bytesPerPixel * data->bestShots[slot].header.height *
                    data->bestShots[slot].header.width);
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
            WriteSharedFile(header, offsetof(BestShotRecordView, comment));
            WriteSharedFile(data->bestShots[slot].comment, sizeof(data->bestShots[slot].comment));
            int packedSize;
            unsigned char *packed = CompressReplayData(data->bestShots[slot].pixels,
                data->bestShots[slot].header.bytesPerPixel * data->bestShots[slot].header.height * data->bestShots[slot].header.width, &packedSize);
            WriteSharedFile(packed, packedSize);
            CloseSharedFileForWrite();
            data->bestShots[slot].pendingSave = 0;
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
            if (data->scores[character * 140 + scene].header.magic == 0x4353)
            {
                data->scores[character * 140 + scene].character = character;
                data->scores[character * 140 + scene].sceneIndex = scene;
                data->scores[character * 140 + scene].header.checksum = 0;
                data->scores[character * 140 + scene].header.checksum =
                    SumAlignedWords(&data->scores[character * 140 + scene], sizeof(SceneScoreRecordView));
                *reinterpret_cast<SceneScoreRecordView *>(raw + offset) = data->scores[character * 140 + scene];
                offset += sizeof(SceneScoreRecordView);
            }
        }
    data->profile.checksum = 0;
    data->profile.checksum = SumAlignedWords(&data->profile, sizeof(data->profile));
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
