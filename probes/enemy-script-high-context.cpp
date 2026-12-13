#include "EnemyActorMotion.hpp"

extern "C" int __stdcall HighEnemyDispatchProbe(EnemyPhoto::PhotoEnemy *actor)
{
    return reinterpret_cast<EnemyPhoto::PhotoEnemyMovement *>(actor->unknown11c0)->DispatchHighScript();
}
