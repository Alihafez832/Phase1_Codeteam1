
#include "SwitchToDesignModeAction.h"
#include "Grid.h"
#include "Output.h"

SwitchToDesignModeAction::SwitchToDesignModeAction(ApplicationManager* pApp)
    : Action(pApp)
{
}

void SwitchToDesignModeAction::ReadActionParameters()
{
    // No input is required to switch to Design Mode.
}

void SwitchToDesignModeAction::Execute()
{
    Grid* pGrid = pManager->GetGrid();

    if (pGrid == NULL)
        return;

    ReadActionParameters();

    pGrid->GetOutput()->CreateDesignModeToolBar();
}

SwitchToDesignModeAction::~SwitchToDesignModeAction()
{
}
