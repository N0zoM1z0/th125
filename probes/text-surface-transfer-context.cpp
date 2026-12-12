#include "TextSurfaceTransfer.hpp"

extern "C" bool __stdcall TextSurfaceTransferProbe(TextSurfaceTransferView *state,
    IDirect3DSurface9 *surface, int x, int y, int width, int height, int mode)
{
    if (mode == 0) return state->ReadFromSurface(surface);
    if (mode == 1) return state->WriteToSurface(surface);
    return state->BlendToSurface(surface, x, y, width, height);
}
