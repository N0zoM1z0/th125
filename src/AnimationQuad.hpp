#pragma once
#include "AnimationCreation.hpp"

struct DebugTextVertexView
{
    CameraVector position;
    float rhw;
    unsigned int color;
    float u, v;
};
struct DebugTextQuadView { DebugTextVertexView vertices[4]; };
extern DebugTextQuadView g_DebugTextQuad;

void __stdcall CalculateDebugTextQuad(CreatedAnimationVmView *vm,
    DebugTextVertexView *topLeft, DebugTextVertexView *topRight,
    DebugTextVertexView *bottomLeft, DebugTextVertexView *bottomRight);

typedef char DebugTextVertexSize[(sizeof(DebugTextVertexView) == 0x1c) ? 1 : -1];
