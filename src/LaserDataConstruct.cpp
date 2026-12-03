#include "CurvedLaserCapture.hpp"
#include <string.h>

extern const CurvedLaserCaptureVtable g_LaserDataInfVtable;

typedef char LaserDataSize[(sizeof(LaserDataCaptureView) == 0x454) ? 1 : -1];
typedef char LaserDataStartupOffset[(offsetof(LaserDataCaptureView, startup) == 0x14) ? 1 : -1];
typedef char LaserDataRecordOffset[(offsetof(LaserDataCaptureView, timedRecords) == 0x84) ? 1 : -1];
typedef char LaserDataRecordSize[(sizeof(LaserTimedRecordView) == 0x34) ? 1 : -1];
typedef char LaserDataLastTimerOffset[(offsetof(LaserDataCaptureView, timer438) == 0x438) ? 1 : -1];

LaserDataCaptureView::LaserDataCaptureView() : vtable(&g_LaserDataInfVtable)
{
    memset(this, 0, sizeof(*this));
    if (!(startup.flags & 1u))
    {
        startup.fraction = 0.0f;
        startup.current = 0;
        startup.previous = -999999;
        startup.scale = &g_AnimationTimeScale;
        startup.flags |= 1;
    }
    startup.fraction = 0.0f;
    startup.current = 0;
    startup.previous = -1;
}
