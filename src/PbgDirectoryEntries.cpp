#include "PbgDirectoryEntries.hpp"
#include <new>
#include <stdlib.h>
#include <string.h>

// Full TH12 0044BAB0..0044BC1A directory parser. Natural new[] must construct
// count+1 physical records with a four-byte vector cookie, using the real
// 9-byte entry constructor and 26-byte entry destructor for EH cleanup.
// The original retains an allocated but null name when malloc fails, and
// continues decoding that directory record without inventing early returns.
PbgResourceEntryView *__stdcall ParsePbgDirectoryEntries(
    const unsigned char *data, unsigned int count, unsigned int tailOffset)
{
    PbgResourceEntryView *entries = new PbgResourceEntryView[count + 1];
    if (!entries) return 0;

    int remaining = static_cast<int>(count);
    PbgResourceEntryView *entry = entries;
    if (remaining > 0)
    {
        do
        {
            unsigned int nameBytes = strlen(reinterpret_cast<const char *>(data)) + 1;
            char *copy = static_cast<char *>(malloc(nameBytes));
            if (copy)
                strcpy(copy, reinterpret_cast<const char *>(data));
            entry->name = copy;
            int alignedNameBytes = static_cast<int>(strlen(
                reinterpret_cast<const char *>(data))) + 1;
            int remainder = alignedNameBytes % 4;
            if (remainder != 0) alignedNameBytes += 4 - remainder;
            data += alignedNameBytes;
            entry->unknown004 = *reinterpret_cast<const unsigned int *>(data);
            data += 4;
            entry->unknown008 = *reinterpret_cast<const unsigned int *>(data);
            data += 4;
            entry->unknown00c = *reinterpret_cast<const unsigned int *>(data);
            data += 4;
            ++entry;
        } while (--remaining);
    }
    entries[count].unknown004 = tailOffset;
    entries[count].unknown008 = 0;
    return entries;
}
