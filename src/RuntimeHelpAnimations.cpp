#include "RuntimeHelp.hpp"
#include "AnimationVmActions.hpp"

void RuntimeHelpView::CreateAnimation(int script)
{
    ids[script] = CreateSecondaryDocumentAnimation(document, script);
}

void RuntimeHelpView::HideAnimation(int script)
{
    SetAnimationInterruptById(ids[script], 1);
}

void RuntimeHelpView::SelectAnimation(int script)
{
    RunAnimationInterruptById(ids[script], 2);
}

void RuntimeHelpView::DeselectAnimation(int script)
{
    RunAnimationInterruptById(ids[script], 3);
}
