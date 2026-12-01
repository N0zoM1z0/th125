#include "AnimationCreation.hpp"
#include <stdlib.h>

CreatedAnimationVmView::~CreatedAnimationVmView()
{
    if (ownedBuffer) free(ownedBuffer);
    ownedBuffer = 0;
}
