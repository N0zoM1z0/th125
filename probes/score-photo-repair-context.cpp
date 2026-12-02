#include "PhotoPixelRepair.hpp"

extern "C" void __stdcall StoredBestShotRepairProbe(BestShotRecordView *record)
{
    RepairStoredBestShotEdges(record);
}
