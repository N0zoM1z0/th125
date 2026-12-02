#include "ScoreProgress.hpp"

int __stdcall IsSceneGroupUnlocked(ScoreDataView *data, int group)
{
    if (group == 0)
        return 1;
    if (group == 13)
    {
        if (CountCapturedScenes(data, 0) < g_SceneUnlockCaptureRequirements[13])
            goto locked;
        if (CountCapturedScenesInGroup(data, group - 1) < g_SceneUnlockGroupCaptureRequirements[13])
            goto locked;
    }
    else if (group != 12)
    {
        if (CountCapturedScenes(data, 0) >= g_SceneUnlockCaptureRequirements[group])
            goto unlocked;
        if (CountCapturedScenesInGroup(data, group - 1) < g_SceneUnlockGroupCaptureRequirements[group])
            goto locked;
    }
    else
    {
        if (!(CountCapturedScenesInGroup(data, 0) >= 1 &&
            CountCapturedScenesInGroup(data, 1) >= 1 &&
            CountCapturedScenesInGroup(data, 2) >= 1 &&
            CountCapturedScenesInGroup(data, 3) >= 1 &&
            CountCapturedScenesInGroup(data, 4) >= 1 &&
            CountCapturedScenesInGroup(data, 5) >= 1 &&
            CountCapturedScenesInGroup(data, 6) >= 1 &&
            CountCapturedScenesInGroup(data, 7) >= 1 &&
            CountCapturedScenesInGroup(data, 8) >= 1 &&
            CountCapturedScenesInGroup(data, 9) >= 1 &&
            CountCapturedScenesInGroup(data, 10) >= 1 &&
            CountCapturedScenesInGroup(data, 11) >= 1))
            goto locked;
        if (CountCapturedScenes(data, 0) < g_SceneUnlockCaptureRequirements[12])
            goto locked;
    }
unlocked:
    return 1;
locked:
    return 0;
}

int FindHighestUnlockedSceneGroup()
{
    int group;
    for (group = 1; group < 14; ++group)
    {
        if (!IsSceneGroupUnlocked(g_ScoreData, group))
            break;
    }
    return group - 1;
}

int __stdcall CountCapturedScenes(ScoreDataView *data, int character)
{
    int count = 0;
    int groups = character ? 13 : 14;
    for (int group = 0; group < groups; ++group)
    {
        for (int scene = 0; scene < g_SceneGroupCounts[group]; ++scene)
        {
            if (data->scores[character * 140 + g_SceneGroups[group][scene].index].flags & 1)
                ++count;
        }
    }
    return count;
}

int __stdcall CountCapturedScenesInGroup(ScoreDataView *data, int group)
{
    int count = 0;
    for (int scene = 0; scene < g_SceneGroupCounts[group]; ++scene)
    {
        if (data->scores[g_SceneGroups[group][scene].index].flags & 1)
            ++count;
    }
    return count;
}

int __stdcall CountSceneAttempts(ScoreDataView *data, int character)
{
    int count = 0;
    for (int group = 0; group < 14; ++group)
    {
        for (int scene = 0; scene < g_SceneGroupCounts[group]; ++scene)
            count += data->scores[character * 140 + g_SceneGroups[group][scene].index].attemptCount;
    }
    return count;
}

int __stdcall CountSceneGroupAttempts(ScoreDataView *data, int character, int group)
{
    int count = 0;
    for (int scene = 0; scene < g_SceneGroupCounts[group]; ++scene)
        count += data->scores[character * 140 + g_SceneGroups[group][scene].index].attemptCount;
    return count;
}

int __stdcall CountAvailableScenes(int character)
{
    int count = 0;
    for (int group = 0; group < 13; ++group)
        count += g_SceneAvailableCounts[group];
    if (!character)
        count += g_SceneAvailableCounts[13];
    return count;
}
