#include "AnimationCreation.hpp"
#include <string.h>

CreatedAnimationVmView::CreatedAnimationVmView()
{
    memset(this, 0, sizeof(*this));
    spriteIndex = -1;
}
