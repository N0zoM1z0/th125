#include "DebugTextOwnership.hpp"
#include "AnimationCreation.hpp"

namespace
{
struct FrontOverlayView
{
    unsigned char unknown000[0x1c83c];
    AnimationDocumentView *document;
    unsigned int unknown1c840;
    AnimationVmId overlayId;
};
typedef char FrontOverlayIdOffset[(offsetof(FrontOverlayView, overlayId) == 0x1c844) ? 1 : -1];
}

void __stdcall StartRuntimeFrontOverlay(float width, float height)
{
    FrontOverlayView *text = reinterpret_cast<FrontOverlayView *>(g_DebugTextManager);
    CameraVector position;
    position.x = width;
    position.y = height;
    position.z = 0.0f;
    if (!text->overlayId)
    {
        AnimationVmId id = CreateDocumentAnimation(text->document, 18, 23, 0, &position);
        text->overlayId = id;
    }
}
