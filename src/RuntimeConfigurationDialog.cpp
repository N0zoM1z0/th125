#include "MainRuntime.hpp"
#include "ReplaySettingsSnapshot.hpp"

extern unsigned int g_RuntimeWindowFlags;

namespace
{
struct RuntimeDialogView
{
    unsigned char unknown000[0x1c8];
    ReplaySettingsSnapshotView settings;
};

enum DialogControl
{
    AskAtLaunch = 202,
    Fullscreen = 204,
    Window640 = 205,
    Window960 = 206,
    Window1280 = 207,
    StartGame = 208
};

const unsigned int kAskAtLaunchFlag = 0x100;
const unsigned int kDialogCancelled = 0x20;
const unsigned int kDialogOpened = 0x40;
const unsigned int kDialogStatus = kDialogCancelled | kDialogOpened;
}

INT_PTR CALLBACK RuntimeConfigurationDialog(HWND window, UINT message, WPARAM wParam, LPARAM)
{
    ReplaySettingsSnapshotView &settings = reinterpret_cast<RuntimeDialogView &>(g_MainRuntime).settings;
    switch (message)
    {
    case WM_COMMAND:
        if (LOWORD(wParam) != StartGame)
            break;
        if (IsDlgButtonChecked(window, AskAtLaunch) == BST_CHECKED)
            settings.flags38 |= kAskAtLaunchFlag;
        else
            settings.flags38 &= ~kAskAtLaunchFlag;

        if (IsDlgButtonChecked(window, Fullscreen) == BST_CHECKED)
            settings.value1d = 0;
        else if (IsDlgButtonChecked(window, Window640) == BST_CHECKED)
            settings.value1d = 1;
        else if (IsDlgButtonChecked(window, Window960) == BST_CHECKED)
            settings.value1d = 2;
        else
            settings.value1d = IsDlgButtonChecked(window, Window1280) == BST_CHECKED ? 3 : 0;
        g_RuntimeWindowFlags &= ~kDialogStatus;
        EndDialog(window, IDYES);
        // Confirmation clears the status and then follows the close path.
    case WM_CLOSE:
        if ((g_RuntimeWindowFlags & kDialogStatus) == kDialogOpened)
            g_RuntimeWindowFlags = (g_RuntimeWindowFlags & ~kDialogOpened) | kDialogCancelled;
        EndDialog(window, IDYES);
        return TRUE;
    case WM_INITDIALOG:
        if (settings.flags38 & kAskAtLaunchFlag)
            SendMessageA(GetDlgItem(window, AskAtLaunch), BM_SETCHECK, BST_CHECKED, 0);
        switch (settings.value1d)
        {
        case 0:
            SendMessageA(GetDlgItem(window, Fullscreen), BM_SETCHECK, BST_CHECKED, 0);
            break;
        case 1:
            SendMessageA(GetDlgItem(window, Window640), BM_SETCHECK, BST_CHECKED, 0);
            break;
        case 2:
            SendMessageA(GetDlgItem(window, Window960), BM_SETCHECK, BST_CHECKED, 0);
            break;
        case 3:
            SendMessageA(GetDlgItem(window, Window1280), BM_SETCHECK, BST_CHECKED, 0);
            break;
        }
        g_RuntimeWindowFlags = (g_RuntimeWindowFlags & ~kDialogCancelled) | kDialogOpened;
        break;
    }
    return FALSE;
}
