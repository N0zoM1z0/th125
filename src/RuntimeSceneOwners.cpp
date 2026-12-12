#include "RuntimeSceneUpdate.hpp"
#include "RuntimeSceneState.hpp"
#include "SceneLifecycle.hpp"
#include "RuntimeThread.hpp"
#include <new>

struct RuntimeTitleMenuView;
struct SceneCompletionRecordTables;
struct RuntimeSceneAuxOwnerView;
extern RuntimeTitleMenuView *g_RuntimeTitleMenu;
extern RuntimeFrontView *g_RuntimeFront;
extern SceneCompletionRecordTables *g_SceneCompletionRecords;
extern RuntimeSceneAuxOwnerView *g_RuntimeSceneAuxOwner;

void __stdcall DestroyRuntimeSceneContents(SceneLifecycleView *scene);
void __stdcall DestroyRuntimeTitleMenuContents(RuntimeTitleMenuView *menu);
void __stdcall DestroyRuntimeFrontContents(RuntimeFrontView *front);
void __stdcall DestroySceneCompletionRecords(SceneCompletionRecordTables *records);
void __stdcall DestroyRuntimeSceneAuxContents(RuntimeSceneAuxOwnerView *owner);

namespace
{
inline int &RuntimeSceneOwnerStatus()
{
    return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0x2b80);
}
}

void DeleteRuntimeScene()
{
    SceneLifecycleView *scene = g_SceneController;
    RuntimeSceneOwnerStatus() = 0;
    if (scene)
    {
        DestroyRuntimeSceneContents(scene);
        ::operator delete(scene);
    }
}

void __stdcall ReleaseRuntimeSceneOwners(MainRuntimeView *self)
{
    SceneLifecycleView *scene = g_SceneController;
    RuntimeSceneState(self).restarting = 1;
    RuntimeSceneOwnerStatus() = 0;
    if (scene)
    {
        DestroyRuntimeSceneContents(scene);
        ::operator delete(scene);
    }

    RuntimeTitleMenuView *menu = g_RuntimeTitleMenu;
    reinterpret_cast<RuntimeThreadView *>(reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0x7f0)->Stop();
    if (menu)
    {
        DestroyRuntimeTitleMenuContents(menu);
        ::operator delete(menu);
    }
    RuntimeFrontView *front = g_RuntimeFront;
    if (front)
    {
        DestroyRuntimeFrontContents(front);
        ::operator delete(front);
    }
    SceneCompletionRecordTables *records = g_SceneCompletionRecords;
    if (records)
    {
        DestroySceneCompletionRecords(records);
        ::operator delete(records);
    }
    RuntimeSceneAuxOwnerView *aux = g_RuntimeSceneAuxOwner;
    if (aux)
    {
        DestroyRuntimeSceneAuxContents(aux);
        ::operator delete(aux);
    }
}
