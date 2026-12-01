#include "BestShotData.hpp"

extern "C" int __stdcall BestShotLoadProbe(int group, int scene, int character)
{
    return LoadBestShotData(group, scene, character);
}
