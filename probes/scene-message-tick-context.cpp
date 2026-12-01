#include "SceneMessageCallbacks.hpp"
#include "Random.hpp"

extern "C" unsigned int __stdcall SceneMessageTickProbe(void *message, int kind,
    TextRandomStateView *random)
{
    switch (kind)
    {
    case 0: TickSceneMessageBase(message); break;
    case 1: TickSceneMessage1(message); break;
    case 2: TickSceneMessage2(message); break;
    case 4: TickSceneMessage4(message); break;
    case 6: TickSceneMessage6(message); break;
    case 8: TickSceneMessage8(message); break;
    }
    return NextRandom32(random);
}
