#include "ScoreRecordLoad.hpp"
#include "AlignedChecksum.hpp"
#include "ByteCipher.hpp"
#include "Archive.hpp"
#include <stdlib.h>

int __stdcall LoadScoreRecords(ScoreDataView *data)
{
    if (data->fileHeader)
    {
        if (data->fileHeader->magic == 0x35323154 && data->fileHeader->version == 2)
        {
            ScatterXorBlocks(reinterpret_cast<unsigned char *>(data->fileHeader + 1),
                data->fileHeader->compressedSize, 0xac, 0x35, 0x10,
                data->fileHeader->compressedSize);
            unsigned char *compressed = reinterpret_cast<unsigned char *>(data->fileHeader + 1);
            data->decompressedData = static_cast<unsigned char *>(malloc(data->fileHeader->uncompressedSize * 4));
            DecompressArchiveData(data->fileHeader->uncompressedSize, compressed,
                data->fileHeader->compressedSize, data->decompressedData);

            int remaining = data->fileHeader->uncompressedSize;
            ScoreRecordHeaderView *record = reinterpret_cast<ScoreRecordHeaderView *>(data->decompressedData);
            while (remaining > 0)
            {
                if (record->magic == 0x4353)
                {
                    if (record->version == 0)
                    {
                        unsigned int checksum = record->checksum;
                        if (SumAlignedWords(sizeof(SceneScoreRecordView), record) - checksum == checksum)
                        {
                            SceneScoreRecordView *scene = reinterpret_cast<SceneScoreRecordView *>(record);
                            data->scores[scene->character * 140 + scene->sceneIndex] = *scene;
                        }
                    }
                }
                else if (record->magic == 0x5453)
                {
                    if (record->version == 1)
                    {
                        unsigned int checksum = record->checksum;
                        if (SumAlignedWords(sizeof(ScoreProfileView), record) - checksum == checksum)
                            data->profile = *reinterpret_cast<ScoreProfileView *>(record);
                    }
                }
                else goto invalid;
                remaining -= record->size;
                if (remaining < 0) goto invalid;
                record = reinterpret_cast<ScoreRecordHeaderView *>(reinterpret_cast<unsigned char *>(record) + record->size);
            }
            return 0;
        }
    }
invalid:
    if (data->fileHeader) free(data->fileHeader);
    data->fileHeader = static_cast<ScoreFileHeaderView *>(malloc(sizeof(ScoreFileHeaderView)));
    *data->fileHeader = ScoreFileHeaderView();
    data->fileHeader->magic = 0x35323154;
    data->fileHeader->version = 2;
    data->fileHeader->unknown00c = 0x100;
    return 0;
}
