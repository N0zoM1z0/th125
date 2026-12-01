#include "AnimationIdCollection.hpp"

extern "C" void __stdcall AnimationIdCollectionProbe(AnimationIdCollectionView *collection)
{
    ReleaseAnimationIdCollection(collection);
}
