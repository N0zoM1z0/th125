#include "BgmClip.hpp"
#include "BgmStreamRead.hpp"

HRESULT __stdcall OpenBgmStreamFile(PausableBgmStreamView *stream, const char *filename,
    const BgmStreamFormatView *format)
{
    if (!filename)
        return E_INVALIDARG;

    TraceBgmStream("Streaming File Open %s\r\n", filename);
    HANDLE file = CreateFileA(filename, GENERIC_READ, FILE_SHARE_READ, 0,
        OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN, 0);
    stream->stream.file = file;
    if (file == INVALID_HANDLE_VALUE)
    {
        char *message;
        FormatMessageA(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM |
            FORMAT_MESSAGE_IGNORE_INSERTS, 0, GetLastError(), 0x400,
            reinterpret_cast<char *>(&message), 0, 0);
        TraceBgmStream(message);
        LocalFree(message);
        return E_FAIL;
    }

    stream->stream.format = format;
    stream->filename = filename;
    if (stream->stream.memoryBacked)
    {
        stream->stream.readHead = stream->stream.data;
        if (format->dataSize > 0)
            stream->stream.dataSize = format->dataSize;
    }
    else if (file)
    {
        SetFilePointer(file, format->dataOffset + g_BgmStreamFileBase, 0, FILE_BEGIN);
        stream->stream.bytesRemaining = stream->stream.format->dataSize;
    }
    stream->stream.clipBytes = stream->stream.bytesRemaining;
    return S_OK;
}

HRESULT __stdcall LoadBgmClipAt(PausableBgmStreamView *stream, const BgmStreamFormatView *format,
    LONG position)
{
    if (stream->stream.memoryBacked)
        return E_FAIL;

    if (stream->stream.file == INVALID_HANDLE_VALUE)
    {
        stream->stream.storageMode = 1;
        stream->stream.memoryBacked = 0;
        OpenBgmStreamFile(stream, stream->filename, format);
        if (stream->stream.file == INVALID_HANDLE_VALUE)
            return E_FAIL;
    }

    stream->stream.format = format;
    TraceBgmStream("%s %d %d\n", reinterpret_cast<const char *>(format),
        format->loopOffset, format->dataSize);
    SeekBgmStream(&stream->stream, position, false);
    stream->stream.clipBytes = stream->stream.bytesRemaining;
    return S_OK;
}

HRESULT __stdcall ResumeBgmPlayback(BgmFadePlayerView *player)
{
    if (!player->buffers)
        return CO_E_NOTINITIALIZED;
    if (!player->unknown034)
        return CO_E_NOTINITIALIZED;

    PausableBgmStreamView *stream = reinterpret_cast<PausableBgmStreamView *>(player->stream);
    player->unknown034 = 0;
    // Retail attempts playback even when reloading the clip fails.
    LoadBgmClipAt(stream, stream->stream.format, stream->pausePosition);
    BgmSoundBufferView *buffer = *player->buffers;
    player->playing = 1;
    return buffer->vtable->play(buffer, 0, player->unknown020, player->loopPlayback);
}
