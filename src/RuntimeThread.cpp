#include "RuntimeThread.hpp"

void RuntimeThreadView::Stop()
{
    if (handle)
    {
        exitRequested = 1;
        active = 0;
        while (WaitForSingleObject(handle, 200) == WAIT_TIMEOUT)
        {
            exitRequested = 1;
            active = 0;
            Sleep(1);
        }
        CloseHandle(handle);
        handle = 0;
        procedure = 0;
    }
}
