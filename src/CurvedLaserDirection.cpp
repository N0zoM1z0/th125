#include "CurvedLaserDirection.hpp"
#include "LaserDirectionControl.hpp"

int CurvedLaserDirectionView::DecelerateAndTurn()
{
    return laser_direction_detail::DecelerateAndTurn<0x630>(this);
}
