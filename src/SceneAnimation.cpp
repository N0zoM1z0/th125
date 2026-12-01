#include "ScenePreview.hpp"
#include "SceneAssets.hpp"
#include "AnimationCreation.hpp"

void __stdcall CreateSceneAnimation(SceneAssetsView *view, int script)
{
    view->animationIds[script] =
        CreateDocumentAnimation(view->document, script, 0x17, 0, 0).value;
}
