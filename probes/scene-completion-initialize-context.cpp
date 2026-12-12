#include "SceneCompletionInitialize.hpp"
#include "SecondaryScriptValues.hpp"

// The observed instruction reads two integer operands after decoding its
// string. Preserve those real dynamic operands, rather than inventing a
// register-specific calling convention.
extern "C" void __stdcall SceneCompletionInitializeProbe(const char *name,
    SecondaryVm *script, int sceneIndex)
{
    ReadSecondaryIntArgument(script, 2);
    int parameter = ReadSecondaryIntArgument(script, 1);
    InitializeSceneCompletion(name, sceneIndex, parameter);
}
