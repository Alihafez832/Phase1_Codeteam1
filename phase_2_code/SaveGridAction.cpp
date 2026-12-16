
#include "SaveGridAction.h"
#include "Grid.h"
#include "Input.h"
#include "Output.h"
#include <fstream>

SaveGridAction::SaveGridAction(
    ApplicationManager* pApp)
    : Action(pApp)
{
    isValid = false;
}

void SaveGridAction::ReadActionParameters()
{
    isValid = false;

    Grid* pGrid = pManager->GetGrid();
    Input* pInput = pGrid->GetInput();
    Output* pOutput = pGrid->GetOutput();

    pOutput->PrintMessage(
        "Save Grid: Enter the file name:");

    fileName = pInput->GetString(pOutput);

    if (fileName.empty())
    {
        pOutput->ClearStatusBar();

        return;
    }

    isValid = true;
}

void SaveGridAction::Execute()
{
    ReadActionParameters();

    if (!isValid)
        return;

    Grid* pGrid = pManager->GetGrid();

    // Open the file and overwrite existing contents
    ofstream OutFile(
        fileName.c_str(),
        ios::out | ios::trunc);

    if (!OutFile.is_open())
    {
        pGrid->PrintErrorMessage(
            "Unable to create the file.");

        return;
    }

    // Write the total number of cards
    OutFile << pGrid->GetCardCount() << endl;

    // Save each card using polymorphism
    pGrid->SaveAll(OutFile);

    OutFile.close();

    if (OutFile.fail())
    {
        pGrid->PrintErrorMessage(
            "An error occurred while saving.");

        return;
    }

    pGrid->GetOutput()->PrintMessage(
        "Grid saved successfully.");
}

SaveGridAction::~SaveGridAction()
{
}

