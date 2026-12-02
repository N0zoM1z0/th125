#include "ScoreProgress.hpp"

extern "C" int __stdcall ScoreProgressProbe(ScoreDataView *data, int group, int character, int mode)
{
    switch (mode)
    {
    case 0: return IsSceneGroupUnlocked(data, group);
    case 1: return FindHighestUnlockedSceneGroup();
    case 2: return CountCapturedScenes(data, character);
    case 3: return CountCapturedScenesInGroup(data, group);
    case 4: return CountSceneAttempts(data, character);
    case 5: return CountSceneGroupAttempts(data, character, group);
    default: return CountAvailableScenes(character);
    }
}
