#include "SceneCompletionRecordOwnership.hpp"
#include "Archive.hpp"
#include "ByteCipher.hpp"
#include "BestShotData.hpp"
#include "FileSystem.hpp"
#include "GameState.hpp"
#include "ResourceFile.hpp"
#include "SharedFile.hpp"
#include <direct.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

unsigned char *__stdcall ReadSharedReplayBytes(unsigned int size);
extern const char g_SceneReplayPathFormat[] = "replay/%s";

int __stdcall LoadSceneCompletionReplay(SceneCompletionOwnedRecords *records, const char *filename)
{
    char path[256];
    unsigned int fileSize;
    unsigned char *compressed;
    strcpy(records->replayFilename, filename);
    if (!(g_GameState.flags & 0x20))
    {
        _chdir(g_SaveWorkingDirectory);
        sprintf(path, g_SceneReplayPathFormat, filename);
        if (!FileExists(path) || OpenSharedFileForRead(path))
            return -1;
        records->recordHeader = reinterpret_cast<CompletionFileHeader *>(ReadSharedReplayBytes(sizeof(CompletionFileHeader)));
        if (records->recordHeader->magic != 0x35323174 || records->recordHeader->version != 1)
        {
            CloseSharedFileForWrite();
            return -1;
        }
        compressed = ReadSharedReplayBytes(records->recordHeader->compressedSize);
        CloseSharedFileForWrite();
        _chdir(g_ReturnWorkingDirectory);
    }
    else
    {
        records->recordHeader = reinterpret_cast<CompletionFileHeader *>(LoadResourceFile(filename, &fileSize, 0));
        compressed = reinterpret_cast<unsigned char *>(records->recordHeader + 1);
    }
    records->replayPayload = static_cast<unsigned char *>(malloc(records->recordHeader->unpackedSize));
    ScatterXorBlocks(compressed, records->recordHeader->compressedSize, 0x5e, 0xe1, 0x800, records->recordHeader->compressedSize);
    ScatterXorBlocks(compressed, records->recordHeader->compressedSize, 0x7d, 0x3a, 0x40, records->recordHeader->compressedSize);
    DecompressArchiveData(records->recordHeader->unpackedSize, compressed,
        records->recordHeader->compressedSize, records->replayPayload);
    records->recordBuffer = reinterpret_cast<CompletionCaptureBuffer *>(records->replayPayload);
    CompletionLiveRecord *record = reinterpret_cast<CompletionLiveRecord *>(records->recordBuffer + 1);
    records->replay[record->scene].values[4] = reinterpret_cast<unsigned int>(record);
    records->replay[record->scene].values[0] = reinterpret_cast<unsigned int>(record + 1);
    records->replay[record->scene].values[2] = records->replay[record->scene].values[0] + record->sampleCount * 3;
    if (!(g_GameState.flags & 0x20) && compressed)
        free(compressed);
    return 0;
}
