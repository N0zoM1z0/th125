#include "ScenePreview.hpp"
#include "SceneAssets.hpp"

struct AnimationDocumentView;

// Native document creation also accepts an optional position. Its body is open.
int *__stdcall CreateDocumentAnimation(AnimationDocumentView *document, int *id,
    int script, int layer, unsigned int flags, const CameraVector *position);

void __stdcall CreateSceneAnimation(SceneAssetsView *view, int script)
{
    int id;
    CreateDocumentAnimation(view->document, &id, script, 0x17, 0, 0);
    view->animationIds[script] = id;
}
