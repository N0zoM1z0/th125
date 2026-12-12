#include "SecondaryGreenTrailEffect.hpp"
#include "Random.hpp"
#include "StageTween.hpp"
#include <stdlib.h>
#include <string.h>

int __fastcall InitializeSecondaryGreenTrailEffect(CreatedAnimationVmView *vm, const CameraVector *position)
{
    SecondaryGreenTrailEffectView *effect = static_cast<SecondaryGreenTrailEffectView *>(malloc(sizeof(*effect)));
    vm->ownedBuffer = effect;
    memset(effect, 0, sizeof(*effect));
    effect->points[0].x = position->x;
    effect->points[0].y = position->y;
    float signedUnit = static_cast<float>(static_cast<float>(NextRandom32(&g_TextRandomState)) *
        (1.0 / 2147483648.0) - 1.0);
    effect->angle = static_cast<float>(signedUnit * static_cast<double>(3.14159265358979323846f));
    SetStageTimer(&effect->time, 1);
    int fade = 0;
    for (int index = 0; index < 16; ++index)
    {
        SecondaryGreenTrailColor &color = effect->colors[index];
        color.value = 0xff40ff00u;
        if (index < 8) color.bytes.blue = static_cast<unsigned char>(255 - index * 32);
        else
        {
            color.bytes.alpha = static_cast<unsigned char>(255 - fade * 16);
            ++fade;
        }
    }
    vm->position = *position;
    vm->layer = 13;
    return 0;
}
