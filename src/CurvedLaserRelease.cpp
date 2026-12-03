#include "CurvedLaserRelease.hpp"
#include "CurvedLaserCapture.hpp"
#include <new>
#include <stdlib.h>

namespace
{
struct LaserActionLinkView
{
    LaserActionLinkView *next;
};
}

int __fastcall ReleaseCurvedLaser(CurvedLaserCaptureView *laser)
{
    LaserActionLinkView *action = reinterpret_cast<LaserActionLinkView *>(&laser->actions)->next;
    while (action)
    {
        LaserActionLinkView *next = action->next;
        ::operator delete(action);
        action = next;
    }
    if (laser->vertices)
    {
        free(laser->vertices);
        laser->vertices = 0;
    }
    if (laser->points)
    {
        free(laser->points);
        laser->points = 0;
    }
    return 0;
}
