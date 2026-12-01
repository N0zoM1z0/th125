#include "MainMenuTick.hpp"
#include "PlayerResources.hpp"
#include "MainRuntime.hpp"
#include <stdlib.h>
#include <string.h>

const char g_MainMenuFilePattern[] = "../../data/*.ecl";

// Remaining dependencies have observed caller-facing interfaces only.
void PrepareMainMenu40D2F0();
void PrepareMainMenuAction40D4E0();
void __stdcall ResetMenuCompanion40D2B0(MenuTaskOwnerView *owner);
void ResetMenuSystem407550();
void ResetMenuSystem410820();
void __stdcall ResetMainMenuFile40D410(MainMenuFileView *file);
void ResetMenuSystem41B2E0();
void ResetMenuSystem40D350();
void ResetMenuSystem40D370();
void DestroyMenuSystem41B840();
void DestroyPlayerSystem4360D0();
void DestroyMenuSystem407800();
void DestroyMenuSystem41F3C0();
void DestroyMenuSystem43EEC0();
void DestroyMenuFile410AB0();
void __stdcall ChangeMainMenuState(MainRuntimeView *runtime, int state);
void __stdcall StartMainMenuScript(const void *script, const MainMenuSpawnView *parameters);

static inline void DisableMenuTasks(MenuTaskOwnerView *owner)
{
    if (owner->tickTask) owner->tickTask->flags.value &= ~2u;
    if (owner->drawTask) owner->drawTask->flags.value &= ~2u;
}

static inline void InitializeMenuCounter(SelectionCounterView *counter, int count)
{
    counter->count = count;
    counter->wrap = 1;
    if (!counter->count) counter->index = 0;
    else if (counter->count < 0) counter->index = counter->count - 1;
    else counter->index = 0;
}

int MainMenuWorkerView::Tick()
{
    switch (state)
    {
    case 0:
        {
            PrepareMainMenu40D2F0();
            WIN32_FIND_DATAA find;
            int count = 0;
            HANDLE handle = FindFirstFileA(g_MainMenuFilePattern, &find);
            if (handle != INVALID_HANDLE_VALUE)
                do { ++count; } while (FindNextFileA(handle, &find));
            FindClose(handle);
            fileCount = count;
            if (count)
            {
                filenames = static_cast<char **>(malloc(count * sizeof(*filenames)));
                handle = FindFirstFileA(g_MainMenuFilePattern, &find);
                for (int i = 0; i < count; ++i)
                {
                    filenames[i] = static_cast<char *>(malloc(strlen(find.cFileName) + 1));
                    strcpy(filenames[i], find.cFileName);
                    if (!FindNextFileA(handle, &find)) break;
                }
                FindClose(handle);
            }
            InitializeMenuCounter(&modeCounter, 3);
            InitializeMenuCounter(&fileCounter, count);
            InitializeMenuCounter(&counter, 1);
            state = 1;
            position.x = 0.0f;
            value790 = 1000;
            position.y = 32.0f;
            position.z = 0.0f;
        }
        break;
    case 1:
        modeCounter.previous = modeCounter.index;
        if ((g_MainMenuInput.pressed & 0x10) || (g_MainMenuInput.repeated & 0x10)) modeCounter.Move(1);
        if ((g_MainMenuInput.pressed & 8) || (g_MainMenuInput.repeated & 8)) modeCounter.Move(-1);
        switch (modeCounter.index)
        {
        case 0:
            fileCounter.previous = fileCounter.index;
            if ((g_MainMenuInput.pressed & 0x40) || (g_MainMenuInput.repeated & 0x40)) fileCounter.Move(1);
            if ((g_MainMenuInput.pressed & 0x20) || (g_MainMenuInput.repeated & 0x20)) fileCounter.Move(-1);
            if (g_MainMenuInput.pressed & 0x80001)
            {
                DestroyMenuSystem41B840();
                DestroyPlayerSystem4360D0();
                DestroyMenuSystem407800();
                DestroyMenuSystem41F3C0();
                DestroyMenuSystem43EEC0();
                DestroyMenuFile410AB0();
                flags &= ~2u;
                loaderThread.Start(reinterpret_cast<RuntimeThreadProcedure>(&MainMenuLoadThreadEntry), this);
                state = 2;
            }
            break;
        case 1:
            if (g_MainMenuFile)
            {
                counter.previous = counter.index;
                if ((g_MainMenuInput.pressed & 0x40) || (g_MainMenuInput.repeated & 0x40)) counter.Move(1);
                if ((g_MainMenuInput.pressed & 0x20) || (g_MainMenuInput.repeated & 0x20)) counter.Move(-1);
                if (g_MainMenuInput.unknown010 & 0x80001)
                {
                    PrepareMainMenuAction40D4E0();
                    ResetPlayerState(g_PlayerSystem);
                    ResetMenuCompanion40D2B0(g_MenuTaskOwner4B677C);
                    ResetMenuSystem407550();
                    ResetMenuSystem410820();
                    ResetMainMenuFile40D410(g_MainMenuFile);
                    ResetMenuSystem41B2E0();
                    ResetMenuSystem40D350();
                    ResetMenuSystem40D370();
                    MainMenuSpawnView parameters;
                    memset(&parameters, 0, sizeof(parameters));
                    parameters.position.x = parameters.position.y = parameters.position.z = 0.0f;
                    parameters.initialValue = 10000;
                    StartMainMenuScript(g_MainMenuFile->counts->entries[counter.index].script, &parameters);
                    state = 4;
                }
            }
            break;
        case 2:
            if (g_MainMenuInput.pressed & 0x80001) ChangeMainMenuState(&g_MainRuntime, 3);
            break;
        }
        break;
    case 4:
        {
            unsigned int previous = g_MainMenuInput.saved.current;
            g_MainMenuInput.saved.current = g_MainMenuInput.current;
            g_MainMenuInput.saved.previous = previous;
            AdvanceMainMenuInput(&g_MainMenuInput);
            g_MainMenuInput.saved.pressed = g_MainMenuInput.pressed;
            if (g_MainMenuInput.pressed & 0x10000000)
            {
                PlayerSystemView *player = g_PlayerSystem;
                DisableMenuTasks(reinterpret_cast<MenuTaskOwnerView *>(player));
                ResetPlayerState(player);
                DisableMenuTasks(g_MenuTaskOwner4B677C);
                ResetMenuSystem407550();
                DisableMenuTasks(reinterpret_cast<MenuTaskOwnerView *>(g_MainMenuFile));
                ResetMainMenuFile40D410(g_MainMenuFile);
                DisableMenuTasks(g_MenuTaskOwner4B68A0);
                ResetMenuSystem40D370();
                state = 1;
            }
        }
        break;
    }
    return 1;
}
