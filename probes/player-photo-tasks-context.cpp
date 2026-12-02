#include "PlayerPhotoTasks.hpp"
extern "C" void (__cdecl *g_PhotoTaskEnableEntry)()=EnablePlayerPhotoTasks;
extern "C" void (__cdecl *g_PhotoTaskDisableEntry)()=DisablePlayerPhotoTasks;
extern "C" void __stdcall PlayerPhotoTasksProbe(int enable)
{
    if (enable) EnablePlayerPhotoTasks();
    else DisablePlayerPhotoTasks();
}
