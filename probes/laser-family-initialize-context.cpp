#include "InfiniteLaserInitialize.hpp"
#include "LineLaserInitialize.hpp"

extern "C" int __stdcall InfiniteLaserInitializeProbe(InfiniteLaserInitializationView *, const InfiniteLaserConfigView *);
extern "C" int __stdcall LineLaserInitializeProbe(LineLaserInitializationView *, const LineLaserConfigView *);

extern "C" int __stdcall LaserFamilyInitializeProbe(InfiniteLaserInitializationView *infinite,
    const InfiniteLaserConfigView *infiniteConfig, LineLaserInitializationView *line,
    const LineLaserConfigView *lineConfig, int kind)
{
    if (kind) return InfiniteLaserInitializeProbe(infinite, infiniteConfig);
    return LineLaserInitializeProbe(line, lineConfig);
}
