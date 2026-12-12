#include "RuntimeSceneUpdate.hpp"
#include "RuntimeSceneState.hpp"
#include "RuntimeCritical.hpp"
#include "SceneLifecycle.hpp"

// Native scene-owner entry points; nominal types of the front and menu
// allocations are not yet established. Keep their calls out of line.
struct RuntimeTitleMenuView;
RuntimeFrontView *CreateRuntimeFront();
RuntimeTitleMenuView *__stdcall StartRuntimeTitleMenu(int mode);
SceneLifecycleView *__stdcall CreateRuntimeScene(int mode);
void DeleteRuntimeScene();
void __stdcall ReleaseRuntimeSceneOwners(MainRuntimeView *self);
void AdvanceRuntimeSceneSelection();
void RestoreRuntimeSceneSelection();
void __cdecl TraceRuntimeScene(const char *format, ...);
extern const char g_RuntimeSceneTrace[] = "scene %d -> %d\r\n";

int __stdcall UpdateRuntimeScene(MainRuntimeView *self)
{
    RuntimeSceneStateView &scene = RuntimeSceneState(self);
    if (scene.current != scene.next)
    {
        if (self->flags & 0x8000)
        {
            EnterCriticalSection(&self->criticalSections[5]);
            ++self->criticalDepth[5];
        }
        scene.previous = scene.current;
        TraceRuntimeScene(g_RuntimeSceneTrace, scene.current, scene.next);
        scene.clearColor = 0xff000000;
        switch (scene.next)
        {
        case 0:
            scene.next = 1;
            scene.front = CreateRuntimeFront();
            if (scene.front) break;
            scene.next = 3;
        case 3:
            ReleaseRuntimeSceneOwners(self);
            LeaveRuntimeCriticalSection(self, 5);
            return 4;
        case 4:
            switch (scene.current)
            {
            case 1:
            case 2:
                StartRuntimeTitleMenu(0);
                break;
            case 7:
                scene.restarting = 1;
                if (g_SceneController->mode74)
                {
                    DeleteRuntimeScene();
                    StartRuntimeTitleMenu(2);
                }
                else
                {
                    DeleteRuntimeScene();
                    StartRuntimeTitleMenu(1);
                }
                break;
            }
            break;
        case 16:
            switch (scene.current)
            {
            case 2:
                break;
            case 7:
                scene.restarting = 1;
                DeleteRuntimeScene();
                break;
            default:
                goto finished;
            }
            scene.next = 4;
            StartRuntimeTitleMenu(1);
            break;
        case 7:
            scene.restarting = 1;
            CreateRuntimeScene(0);
            break;
        case 13:
            scene.next = 7;
            scene.restarting = 1;
            CreateRuntimeScene(1);
            break;
        case 12:
            scene.restarting = 1;
            DeleteRuntimeScene();
            AdvanceRuntimeSceneSelection();
            scene.next = 7;
            CreateRuntimeScene(0);
            break;
        case 10:
            scene.restarting = 0;
            DeleteRuntimeScene();
            scene.next = 7;
            RestoreRuntimeSceneSelection();
            CreateRuntimeScene(0);
            break;
        case 11:
            scene.restarting = 0;
            DeleteRuntimeScene();
            scene.next = 7;
            RestoreRuntimeSceneSelection();
            CreateRuntimeScene(1);
            break;
        case 14:
            scene.restarting = 0;
            DeleteRuntimeScene();
            scene.next = 7;
            CreateRuntimeScene(0);
            break;
        case 17:
            ReleaseRuntimeSceneOwners(self);
            LeaveRuntimeCriticalSection(self, 5);
            return 5;
        }
finished:
        scene.current = scene.next;
        if (self->flags & 0x8000)
        {
            LeaveCriticalSection(&self->criticalSections[5]);
            --self->criticalDepth[5];
        }
    }
    return 1;
}
