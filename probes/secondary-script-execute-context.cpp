#include "PhotoEnemyState.hpp"

namespace EnemyPhoto
{
int __stdcall RunEnemyScriptContexts(PhotoEnemy *actor, float frames);
}

// The actor tick's script step is the interpreter's only native caller chain.
extern "C" int __stdcall SecondaryScriptExecuteProbe(EnemyPhoto::PhotoEnemy *actor, float frames)
{
    return EnemyPhoto::RunEnemyScriptContexts(actor, frames);
}
