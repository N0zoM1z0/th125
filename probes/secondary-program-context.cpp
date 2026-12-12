#include "SecondaryProgram.hpp"

// Keep both real program lookup callers and the qualified install entry.
// This does not construct the incomplete program view.
extern "C" int __stdcall SecondaryProgramProbe(int kind, SecondaryProgramView *program,
    SecondaryManagerProgramView *manager, void *data)
{
    switch (kind)
    {
    case 0: return program->SecondaryProgramView::Install(data);
    case 1: return manager->Initialize(program, static_cast<const char *>(data));
    case 2: return manager->Select(program, static_cast<const char *>(data));
    }
    return reinterpret_cast<int>(FindSecondarySubroutine(program, static_cast<const char *>(data)));
}
