#include "ScenePreview.hpp"
extern "C" BestShotRecordView *__stdcall BestShotRecordProbe(int character, int scene)
{
    return GetBestShotRecord(character, scene);
}
