#include "RuntimeHelp.hpp"
#include "ResourceFile.hpp"
#include "MainRuntime.hpp"

void LoadRuntimeHelpImage()
{
    RuntimeHelpView *help = reinterpret_cast<RuntimeHelpView *>(g_RuntimeSceneAuxOwner);
    unsigned char *image = LoadResourceFile(help->filename, &help->imageBytes, 0);
    help = reinterpret_cast<RuntimeHelpView *>(g_RuntimeSceneAuxOwner);
    help->image = image;
    help->pageState = 3;
    g_MainRuntime.sceneAssetWorkerActive = 0;
    g_MainRuntime.sceneAssetExitRequested = 1;
}
