#include "LaserScriptLookup.hpp"

LaserDataCaptureView *__stdcall FindScriptLaser(LaserDataCaptureView *start, unsigned int id)
{
    if (!start)
        start = g_PlayerCameraLaserScore->sentinel.next;
    if (id)
        for (LaserDataCaptureView *laser = start; laser; laser = laser->next)
            if (laser->id == id)
                return laser;
    return 0;
}
