#include "SceneAssets.hpp"
#include "SceneAssetRuntime.hpp"

extern "C" void __stdcall SceneAssetsProbe()
{
    ProcessSceneAssetQueue();
}

extern "C" void __stdcall SceneAssetCriticalProbe(MainRuntimeView *runtime, int index)
{
    EnterRuntimeCriticalSection(runtime, index);
    LeaveRuntimeCriticalSection(runtime, index);
}
