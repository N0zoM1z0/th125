#include "StraightLaserContact.hpp"

typedef int (LineLaserContactView::*LineContactSlot)(const CameraVector *, float);
typedef int (InfiniteLaserContactView::*InfiniteContactSlot)(const CameraVector *, float);
LineContactSlot volatile g_LineContactSlot = &LineLaserContactView::Contact;
InfiniteContactSlot volatile g_InfiniteContactSlot = &InfiniteLaserContactView::Contact;

extern "C" int __stdcall StraightLaserContactProbe(LineLaserContactView *line,
    InfiniteLaserContactView *infinite, const CameraVector *center, float radius)
{
    if (line) return (line->*g_LineContactSlot)(center, radius);
    return (infinite->*g_InfiniteContactSlot)(center, radius);
}
