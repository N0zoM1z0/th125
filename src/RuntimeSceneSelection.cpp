#include "BestShotData.hpp"

// Two scene indices are kept separately from the group/scene cursor.
struct RuntimeSceneSelectionView
{
    int current, previous, group, scene;
};
extern RuntimeSceneSelectionView g_RuntimeSceneSelection;

void RestoreRuntimeSceneSelection()
{
    SelectedSceneView *selected = &g_SceneGroups[g_RuntimeSceneSelection.group][g_RuntimeSceneSelection.scene];
    g_RuntimeSceneSelection.current = g_RuntimeSceneSelection.previous;
    g_SelectedScene = selected;
}

void AdvanceRuntimeSceneSelection()
{
    int scene = g_RuntimeSceneSelection.scene + 1;
    int group = g_RuntimeSceneSelection.group;
    SelectedSceneView *selected = &g_SceneGroups[group][scene];
    g_RuntimeSceneSelection.scene = scene;
    g_SelectedScene = selected;
    g_RuntimeSceneSelection.current = group * 10 + scene;
    g_RuntimeSceneSelection.previous = g_RuntimeSceneSelection.current;
}
