#include "SceneAssetQueueOverflow.hpp"

int PushSceneAssetWordClamped(SceneAssetQueueView *queue, unsigned int value)
{
    if (queue->count >= queue->capacity)
        queue->count = queue->capacity - 1;
    queue->values[queue->count].word = value;
    ++queue->count;
    return queue->count;
}
