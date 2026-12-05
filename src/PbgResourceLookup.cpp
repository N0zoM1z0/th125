#include "PbgResFileRuntime.hpp"
#include <windows.h>
#include <string.h>

extern const char g_PbgArchiveResourceSuffix[5];

PbgResResourceRecordView *__fastcall FindPbgResourceRecord(const char *filename)
{
    char normalized[MAX_PATH];
    const char *slash = strchr(filename, '/');
    const char *path = slash ? slash + 1 : filename;
    int suffixOffset = static_cast<int>(path - filename) - 1;
    const char *read=filename;
    char ch;
    do { ch = *read; normalized[read - filename] = ch; ++read; } while (ch);
    if (suffixOffset >= 0)
    {
        unsigned int first = *reinterpret_cast<const unsigned int *>(g_PbgArchiveResourceSuffix);
        unsigned char last = g_PbgArchiveResourceSuffix[4];
        char *destination = normalized + suffixOffset;
        *reinterpret_cast<unsigned int *>(destination) = first;
        destination[4] = last;
    }
    PbgResResourceRecordView *record = g_PbgResFileEntries;
    int count = g_PbgResFileCount;
    for (int i = 0; i < count; ++i, ++record)
    {
        if (strcmp(record->filename, normalized) == 0)
            return record;
    }
    return 0;
}
