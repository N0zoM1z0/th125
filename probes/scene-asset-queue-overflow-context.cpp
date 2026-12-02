#include "SceneAssetQueueOverflow.hpp"

extern "C" int __stdcall QueueOverflowProbe(SceneAssetQueueView *queue, unsigned int value)
{
    return PushSceneAssetWordClamped(queue, value);
}
