#include "SceneAssets.hpp"

int SceneAssetQueueView::Pop()
{
    if (count > 0)
    {
        int value = static_cast<int>(values[0].word);
        --count;
        for (int i = 0; i < 15; ++i) values[i].word = values[i + 1].word;
        return value;
    }
    return 0;
}

int SceneAssetQueueView::PushPointer(unsigned char *value)
{
    if (count < capacity)
    {
        values[count].pointer = value;
        ++count;
        return count;
    }
    return -1;
}

int SceneAssetQueueView::PushWord(unsigned int value)
{
    if (count < capacity)
    {
        values[count].word = value;
        ++count;
        return count;
    }
    return -1;
}
