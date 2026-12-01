#include "PlayerLifecycle.hpp"
#include <string.h>

PlayerSystemView *g_PlayerSystem;

PlayerSystemView::PlayerSystemView()
{
    memset(this, 0, sizeof(*this));
    g_PlayerSystem = this;
}
