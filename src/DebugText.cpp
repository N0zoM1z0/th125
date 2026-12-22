#include "DebugText.hpp"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

inline void ResetDebugTextTimer(StageTimerView *time)
{
    if (!(time->flags & 1))
    {
        time->fraction = 0;
        time->current = 0;
        time->previous = -999999;
        time->scale = &g_AnimationTimeScale;
        time->flags |= 1;
    }
    time->fraction = 0;
    time->current = 0;
    time->previous = -1;
}

DebugTextId DebugTextManagerView::Add(const CameraVector *position, const char *text)
{
    if (count >= 320)
        return DebugTextId(0);
    DebugTextEntryView *entry = &entries[count++];
    strcpy(entry->text, text);
    entry->position = *position;
    entry->color = color;
    entry->unknown11c = unknown1c800;
    entry->unknown120 = unknown1c804;
    entry->unknown128 = unknown1c808;
    entry->flags = unknown1c814;
    entry->unknown130 = unknown1c810;
    entry->unknown134 = unknown1c818;
    entry->unknown138 = unknown1c81c;
    entry->unknown13c = unknown1c820;
    entry->unknown140 = unknown1c824;
    entry->unknown144 = unknown1c7fc;
    entry->shadow = color;
    entry->unknown118 = unknown1c7f8;
    ResetDebugTextTimer(&entry->time);
    entry->unknown148 = unknown1c828;
    entry->unknown14c = unknown1c82c;
    if (++nextId == 0)
        nextId = 1;
    DebugTextId id(nextId);
    entry->id = id.value;
    return id;
}

// Formats with the manager's current style, without the plain-text flag override.
DebugTextId __cdecl DebugTextManagerView::PrintStyled(const CameraVector *position,
    const char *format, ...)
{
    char text[256];
    va_list arguments;
    va_start(arguments, format);
    vsprintf(text, format, arguments);
    va_end(arguments);
    DebugTextId id;
    id = Add(position, text);
    return id;
}

DebugTextId __cdecl DebugTextManagerView::Print(const CameraVector *position,
    const char *format, ...)
{
    char text[256];
    va_list arguments;
    va_start(arguments, format);
    vsprintf(text, format, arguments);
    va_end(arguments);
    DebugTextId id;
    id = Add(position, text);
    entries[count - 1].flags = 1;
    return id;
}
