#include "ReplaySettingsSnapshot.hpp"
#include <new>
extern "C" void __stdcall ReplaySettingsSnapshotProbe(ReplaySettingsSnapshotView *self)
{new(self) ReplaySettingsSnapshotView;}
