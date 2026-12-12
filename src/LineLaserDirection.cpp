#include "LineLaserDirection.hpp"
#include "LaserDirectionControl.hpp"

int LineLaserDirectionView::DecelerateAndTurn()
{
    return laser_direction_detail::DecelerateAndTurn<0x638>(this);
}
