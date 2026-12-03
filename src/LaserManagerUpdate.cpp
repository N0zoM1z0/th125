#include "LaserManagerUpdate.hpp"
#include "LaserManagerLifecycle.hpp"
#include "SceneLifecycle.hpp"
#include <new>

namespace
{
struct RunningLaserView;
struct RunningLaserVtableView
{
    void *slot0, *slot1;
    int (__thiscall *update)(RunningLaserView *);
    int (__thiscall *draw)(RunningLaserView *);
    void (__thiscall *release)(RunningLaserView *);
};
struct RunningLaserView
{
    const RunningLaserVtableView *vtable;
    RunningLaserView *previous, *next;
    int state;
    unsigned char unknown010[4];
    StageTimerView time;
    unsigned char unknown028[0x7c - 0x28];
    unsigned char remove, active;
};
typedef char RunningLaserTimeOffset[(offsetof(RunningLaserView, time) == 0x14) ? 1 : -1];
typedef char RunningLaserRemoveOffset[(offsetof(RunningLaserView, remove) == 0x7c) ? 1 : -1];

static __forceinline void RemoveRunningLaser(PlayerCameraLaserScoreView *manager, RunningLaserView *laser)
{
    laser->vtable->release(laser);
    --manager->count;
    laser->previous->next = laser->next;
    if (laser->next) laser->next->previous = laser->previous;
    if (manager->tail == reinterpret_cast<LaserDataCaptureView *>(laser))
        manager->tail = reinterpret_cast<LaserDataCaptureView *>(laser->previous);
    ::operator delete(laser);
}
}

int __stdcall UpdateLaserManager(PlayerCameraLaserScoreView *manager)
{
    RunningLaserView *laser = reinterpret_cast<RunningLaserView *>(manager->sentinel.next);
    while (laser)
    {
        RunningLaserView *next = laser->next;
        if (laser->remove == 0 || ++laser->remove < 2)
            goto update;

    retire:
        RemoveRunningLaser(manager, laser);
        laser = next;
        continue;

    update:
        if (laser->state == 1)
            RemoveRunningLaser(manager, laser);
        else if (laser->vtable->update(laser))
            goto retire;
        else
        {
            StageTimerView &time = laser->time;
            time.previous = time.current;
            if (*time.scale > static_cast<double>(0.99f) && *time.scale < 1.01f)
            {
                time.current = static_cast<int>(static_cast<unsigned int>(time.current) + 1);
                time.fraction = static_cast<float>(time.fraction + 1.0);
            }
            else
            {
                time.fraction = *time.scale + time.fraction;
                time.current = static_cast<int>(time.fraction);
            }
            laser->active = 1;
        }
        laser = next;
    }
    return 1;
}

int __stdcall DrawLaserManager(PlayerCameraLaserScoreView *manager)
{
    for (RunningLaserView *laser = reinterpret_cast<RunningLaserView *>(manager->sentinel.next); laser; )
    {
        RunningLaserView *next = laser->next;
        if (laser->state != 1) laser->vtable->draw(laser);
        laser = next;
    }
    return 1;
}

int __fastcall LaserManagerTickCallback(void *context)
{
    PlayerCameraLaserScoreView *manager = static_cast<PlayerCameraLaserScoreView *>(context);
    unsigned int flags = g_SceneController->flags;
    if ((flags | (flags >> 2)) & 1) return 1;
    if (flags & 0x400) return 1;
    if (flags & 2)
    {
        float scale = g_AnimationTimeScale;
        g_AnimationTimeScale = 0.0f;
        int result = UpdateLaserManager(manager);
        g_AnimationTimeScale = scale;
        return result;
    }
    return UpdateLaserManager(manager);
}

int __fastcall LaserManagerDrawCallback(void *context)
{
    if (g_SceneController->flags & 4) return 1;
    return DrawLaserManager(static_cast<PlayerCameraLaserScoreView *>(context));
}
