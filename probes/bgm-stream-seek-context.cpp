#include "BgmStreamRead.hpp"

// Tail of the stream-selection function at 0x466B10: after opening the
// archive, seek to the selected clip and save the count for drain checks.
extern "C" void __stdcall BgmSelectClipProbe(BgmStreamView *stream, const BgmStreamFormatView *format, LONG offset)
{
    stream->format = format;
    SeekBgmStream(stream, offset, false);
    stream->clipBytes = stream->bytesRemaining;
}
