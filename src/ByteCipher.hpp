#pragma once

// Ordinary source declarations for the reviewed TH12 byte transforms. The
// pinned LTCG producer recovers native AL key input and five stack arguments;
// no private register assignments are imposed by these declarations.
unsigned char * __stdcall ScatterXorBlocks(unsigned char *data, int size,
    unsigned char key, unsigned char step, int blockSize, int limit);
unsigned char * __stdcall GatherXorBlocks(unsigned char *data, int size,
    unsigned char key, unsigned char step, int blockSize, int limit);
