#include "AnimationVmArrayOwner.hpp"
#include <string.h>

AnimationVmArrayOwnerView::AnimationVmArrayOwnerView()
{
    memset(this, 0, sizeof(*this));
    flags |= 2;
}
