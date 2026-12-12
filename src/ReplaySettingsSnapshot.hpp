#pragma once
#include "JoystickInput.hpp"

// Complete3Ch embedded block copied between session+24 and replay payload+18.
struct ReplaySettingsSnapshotView
{
    unsigned int value00;
    JoystickBindingsView bindings;
    short thresholdX,thresholdY;
    unsigned char value1a,value1b,value1c,value1d,value1e,value1f,value20,value21,value22,value23;
    unsigned int unknown24;
    int value28,value2c;
    unsigned int unknown30,unknown34,flags38;
    ReplaySettingsSnapshotView(){Initialize();}
    void Initialize();
};
typedef char ReplaySettingsSnapshotLayout[(sizeof(ReplaySettingsSnapshotView)==0x3c &&
    offsetof(ReplaySettingsSnapshotView,bindings)==4 &&
    offsetof(ReplaySettingsSnapshotView,thresholdX)==0x16 &&
    offsetof(ReplaySettingsSnapshotView,flags38)==0x38)?1:-1];
