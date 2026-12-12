#include "RuntimeHelp.hpp"
#include "AnimationVmActions.hpp"

void __stdcall CreateHelpAnimation(RuntimeHelpView *help, int script)
{
    help->ids[script] = CreateSecondaryDocumentAnimation(help->document, script);
}

void __stdcall HideHelpAnimation(RuntimeHelpView *help, int script)
{
    SetAnimationInterruptById(help->ids[script], 1);
}

void __stdcall SelectHelpAnimation(RuntimeHelpView *help, int script)
{
    RunAnimationInterruptById(help->ids[script], 2);
}

void __stdcall DeselectHelpAnimation(RuntimeHelpView *help, int script)
{
    RunAnimationInterruptById(help->ids[script], 3);
}
