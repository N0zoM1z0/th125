#include "StageScript.hpp"
#include "SceneInput.hpp"

extern "C" void StageScriptProbe()
{
    ResetSceneInput();
    InitializeStageAnimations();
    DelayStageScene();
}
