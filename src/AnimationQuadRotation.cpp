#include "AnimationQuadRotation.hpp"
#include "AnimationQuadDraw.hpp"

struct RotatedQuadVmView
{
    unsigned char unknown000[0x2c];
    float angle;
    unsigned char unknown030[0x60 - 0x30];
    float width, height;
    unsigned char unknown068[0x444 - 0x68];
    CameraVector offset;
};

void __stdcall CalculateRotatedAnimationQuad(CreatedAnimationVmView *vm,
    DebugTextVertexView *topLeft, DebugTextVertexView *topRight,
    DebugTextVertexView *bottomLeft, DebugTextVertexView *bottomRight)
{
    RotatedQuadVmView *data = reinterpret_cast<RotatedQuadVmView *>(vm);
    float angle = data->angle;
    if (vm->parent && !(vm->flags2 & 0x100))
        angle += reinterpret_cast<RotatedQuadVmView *>(vm->parent)->angle;
    float cosine, sine;
    // Compute both components under the active x87 control word.
    __asm {
        fld angle
        fsincos
        fstp cosine
        fstp sine
    }
    float centerX = vm->position.x + vm->origin.x + data->offset.x;
    float centerY = vm->position.y + vm->origin.y + data->offset.y;
    float width = data->width * vm->scale040[0] * vm->scaleX;
    float height = data->height * vm->scale040[1] * vm->scaleY;
    if (vm->parent && !(vm->flags2 & 0x100))
    {
        CreatedAnimationVmView *parent = vm->parent;
        RotatedQuadVmView *parentData = reinterpret_cast<RotatedQuadVmView *>(parent);
        centerX += parent->position.x + parent->origin.x + parentData->offset.x;
        centerY += parent->position.y + parent->origin.y + parentData->offset.y;
        width = parent->scaleX * parent->scale040[0] * width;
        height = parent->scaleY * parent->scale040[1] * height;
    }
    float x[4], y[4];
    switch ((vm->flags >> 20) & 3)
    {
    case 0:
        x[0] = x[2] = static_cast<float>(-width * 0.5);
        x[1] = x[3] = static_cast<float>(width * 0.5);
        break;
    case 1:
        x[0] = x[2] = 0.0f;
        x[1] = x[3] = width;
        break;
    case 2:
        x[0] = x[2] = -width;
        x[1] = x[3] = 0.0f;
        break;
    }
    switch ((vm->flags >> 22) & 3)
    {
    case 0:
        y[0] = y[1] = static_cast<float>(-height * 0.5);
        y[2] = y[3] = static_cast<float>(height * 0.5);
        break;
    case 1:
        y[0] = y[1] = 0.0f;
        y[2] = y[3] = height;
        break;
    case 2:
        y[0] = y[1] = -height;
        y[2] = y[3] = 0.0f;
        break;
    }
    topLeft->position.x = cosine * x[0] - sine * y[0] + centerX;
    topLeft->position.y = cosine * y[0] + sine * x[0] + centerY;
    topRight->position.x = x[1] * cosine - y[1] * sine + centerX;
    topRight->position.y = y[1] * cosine + x[1] * sine + centerY;
    bottomLeft->position.x = x[2] * cosine - y[2] * sine + centerX;
    bottomLeft->position.y = y[2] * cosine + sine * x[2] + centerY;
    bottomRight->position.x = x[3] * cosine - y[3] * sine + centerX;
    bottomRight->position.y = y[3] * cosine + x[3] * sine + centerY;
    topLeft->position.z = topRight->position.z = bottomLeft->position.z = bottomRight->position.z =
        vm->position.z + vm->origin.z + data->offset.z;
}

void __stdcall DrawRotatedAnimationVm(AnimationManagerView *manager,
    CreatedAnimationVmView *vm)
{
    CalculateRotatedAnimationQuad(vm, &g_DebugTextQuad.vertices[0],
        &g_DebugTextQuad.vertices[1], &g_DebugTextQuad.vertices[2], &g_DebugTextQuad.vertices[3]);
    DrawDebugTextVm(manager, vm, 0);
}
