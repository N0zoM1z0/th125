#include "PbgLowLevelFile.hpp"

unsigned char PbgLowLevelFileView::Open(const char *filename, const char *mode)
{
    unsigned int creation = 0;
    int append = 0;
    char resolvedPath[MAX_PATH];
    typedef void (__thiscall *Close)(PbgLowLevelFileView *);
    reinterpret_cast<Close>(vtable[1])(this);
    const char *cursor = mode;
    while (*cursor)
    {
        char ch = *cursor;
        if (ch == 'r')
        {
            access = GENERIC_READ;
            creation = OPEN_EXISTING;
            break;
        }
        if (ch == 'w')
        {
            DeleteFileA(filename);
            access = GENERIC_WRITE;
            creation = CREATE_ALWAYS;
            break;
        }
        if (ch == 'a')
        {
            append = 1;
            access = GENERIC_WRITE;
            creation = OPEN_ALWAYS;
            break;
        }
        ++cursor;
    }
    if (!*cursor) return 0;
    ResolvePbgDiskPath(resolvedPath, filename);
    handle = CreateFileA(resolvedPath, access, FILE_SHARE_READ, 0,
        creation, FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN, 0);
    if (handle == INVALID_HANDLE_VALUE) return 0;
    if (append) SetFilePointer(handle, 0, 0, FILE_END);
    return 1;
}
