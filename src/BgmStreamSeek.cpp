#include "BgmStreamRead.hpp"

HRESULT __stdcall SeekBgmStream(BgmStreamView *stream, LONG offset, bool useLoopOffset)
{
    if (stream->memoryBacked)
    {
        const unsigned char *data = stream->data;
        const BgmStreamFormatView *format = stream->format;
        stream->readHead = data;
        if (format->dataSize > 0)
            stream->dataSize = format->dataSize;
        if (useLoopOffset && format->loopOffset > 0)
        {
            stream->readHead = data + format->loopOffset;
            return S_OK;
        }
    }
    else
    {
        HANDLE file = stream->file;
        if (file == INVALID_HANDLE_VALUE || !file) return CO_E_NOTINITIALIZED;
        if (useLoopOffset)
        {
            const BgmStreamFormatView *format = stream->format;
            if (format->loopOffset > 0)
            {
                SetFilePointer(file, format->loopOffset + format->dataOffset + g_BgmStreamFileBase, 0, FILE_BEGIN);
                format = stream->format;
                stream->bytesRemaining = format->dataSize - format->loopOffset;
                return S_OK;
            }
        }
        if (!offset)
        {
            SetFilePointer(file, stream->format->dataOffset + g_BgmStreamFileBase, 0, FILE_BEGIN);
            stream->bytesRemaining = stream->format->dataSize;
            return S_OK;
        }
        SetFilePointer(file, g_BgmStreamFileBase + offset, 0, FILE_BEGIN);
        const BgmStreamFormatView *format = stream->format;
        stream->bytesRemaining = format->dataSize + format->dataOffset - offset;
    }
    return S_OK;
}
