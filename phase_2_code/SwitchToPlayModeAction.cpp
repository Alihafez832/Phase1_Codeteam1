#include "SwitchToPlayModeAction.h"
#include "Grid.h"
#include "Output.h"

SwitchToPlayModeAction::SwitchToPlayModeAction(ApplicationManager* pApp)
    : Action(pApp)
{
}

void SwitchToPlayModeAction::ReadActionParameters()
{
    // No input is required to switch to Play Mode.
}

void SwitchToPlayModeAction::Execute()
{
    Grid* pGrid = pManager->GetGrid();

    if (pGrid == NULL)
        return;

    ReadActionParameters();

    pGrid->GetOutput()->CreatePlayModeToolBar();
}

SwitchToPlayModeAction::~SwitchToPlayModeAction()
{
}