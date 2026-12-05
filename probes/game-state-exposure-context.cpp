// Non-runnable caller: the scene lifecycle passes &g_GameState to the state
// refresh, so the game state is address-exposed to the whole LTCG graph.
#include "../src/GameState.hpp"

extern "C" void __stdcall GameStateExposureProbe()
{
    RefreshSceneState(&g_GameState);
}
