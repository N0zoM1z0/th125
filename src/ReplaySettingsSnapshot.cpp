#include "ReplaySettingsSnapshot.hpp"
#include <string.h>
#include <limits.h>

void ReplaySettingsSnapshotView::Initialize()
{
    memset(this,0,sizeof(*this));
    flags38|=0x100u;
    thresholdX=600;
    value1a=0;value1d=0;value1e=0;
    value00=0x120501;
    thresholdY=thresholdX;
    value1b=1;value1c=1;
    memcpy(&bindings,&g_JoystickBindings,sizeof(bindings));
    value1f=2;value23=2;value22=0;value20=100;value21=80;
    value28=INT_MIN;value2c=INT_MIN;
}
