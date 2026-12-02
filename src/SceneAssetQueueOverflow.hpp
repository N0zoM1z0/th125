#pragma once
#include "SceneAssets.hpp"

// Insert a word, replacing the final slot when the queue is full.
// As in the target, the caller must supply a positive, valid capacity.
int PushSceneAssetWordClamped(SceneAssetQueueView *queue, unsigned int value);
