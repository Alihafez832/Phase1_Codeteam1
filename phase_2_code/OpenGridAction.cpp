
#include "OpenGridAction.h"
#include "Grid.h"
#include "Input.h"
#include "Output.h"
#include "Card.h"

#include "Card_LDR.h"
#include "Card_SNK.h"
#include "Card_CEL.h"
#include "Card_CRD.h"
#include "Card_MOV.h"
#include "Card_DIC.h"
#include "Card_BNS.h"

#include "Card_KNG.h"
#include "Card_QUN.h"
#include "Card_ROK.h"
#include "Card_NYT.h"

#include <fstream>
#include <climits>

OpenGridAction::OpenGridAction(
    ApplicationManager* pApp)
    : Action(pApp)
{
    isValid = false;
}

void OpenGridAction::ReadActionParameters()
{
    isValid = false;

    Grid* pGrid = pManager->GetGrid();
    Input* pInput = pGrid->GetInput();
    Output* pOutput = pGrid->GetOutput();

    pOutput->PrintMessage(
        "Open Grid: Enter the file name:");

    fileName = pInput->GetString(pOutput);

    if (fileName.empty())
    {
        pOutput->ClearStatusBar();

        return;
    }

    isValid = true;
}

Card* OpenGridAction::CreateCard(
    const string& code,
    const CellPosition& position)
{
    if (code == "LDR")
        return new Card_LDR(position);

    if (code == "SNK")
        return new Card_SNK(position);

    if (code == "CEL")
        return new Card_CEL(position);

    if (code == "CRD")
        return new Card_CRD(position);

    if (code == "MOV")
        return new Card_MOV(position);

    if (code == "DIC")
        return new Card_DIC(position);

    if (code == "BNS")
        return new Card_BNS(position);

    if (code == "KNG")
        return new Card_KNG(position);

    if (code == "QUN")
        return new Card_QUN(position);

    if (code == "ROK")
        return new Card_ROK(position);

    if (code == "NYT")
        return new Card_NYT(position);

    return NULL;
}

void OpenGridAction::Execute()
{
    ReadActionParameters();

    if (!isValid)
        return;

    Grid* pGrid = pManager->GetGrid();

    ifstream Infile(fileName.c_str());

    if (!Infile.is_open())
    {
        pGrid->PrintErrorMessage(
            "File not found or cannot be opened.");

        return;
    }

    const int maxCards =
        NumVerticalCells * NumHorizontalCells - 2;

    int cardCount = 0;

    if (!(Infile >> cardCount) ||
        cardCount < 0 ||
        cardCount > maxCards)
    {
        Infile.close();

        pGrid->PrintErrorMessage(
            "Invalid number of cards in file.");

        return;
    }

    // Temporarily store the loaded cards
    Card* loadedCards[maxCards] = {};

    int loadedCount = 0;
    int kingCount = 0;

    bool loadSuccessful = true;

    for (int i = 0; i < cardCount; i++)
    {
        int id = 0;
        int cellNum = 0;
        string code;

        // Read the common card information
        if (!(Infile >> id >> code >> cellNum))
        {
            loadSuccessful = false;
            break;
        }

        if (id <= 0 || id == INT_MAX ||
            cellNum < 1 ||
            cellNum >
            NumVerticalCells * NumHorizontalCells)
        {
            loadSuccessful = false;
            break;
        }

        CellPosition position(cellNum);

        if (!position.IsValidCell())
        {
            loadSuccessful = false;
            break;
        }

        // Reject duplicate IDs and occupied cells
        bool duplicate = false;

        for (int j = 0; j < loadedCount; j++)
        {
            if (loadedCards[j]->GetCardID() == id ||
                loadedCards[j]->GetPosition()
                .GetCellNum() == cellNum)
            {
                duplicate = true;
                break;
            }
        }

        if (duplicate)
        {
            loadSuccessful = false;
            break;
        }

        // Check the maximum number of Kings
        if (code == "KNG")
        {
            kingCount++;

            if (kingCount > 2)
            {
                loadSuccessful = false;
                break;
            }
        }

        // Create the appropriate card object
        Card* pCard = CreateCard(code, position);

        if (pCard == NULL)
        {
            loadSuccessful = false;
            break;
        }

        pCard->SetCardID(id);

        // Read card-specific attributes
        pCard->Load(Infile);

        if (Infile.fail() ||
            !pCard->IsValidPosition(position))
        {
            delete pCard;

            loadSuccessful = false;
            break;
        }

        loadedCards[loadedCount] = pCard;

        loadedCount++;
    }

    // Reject unexpected additional data
    if (loadSuccessful)
    {
        string extra;

        if (Infile >> extra)
        {
            loadSuccessful = false;
        }
    }

    Infile.close();

    // If loading failed, preserve the old grid
    if (!loadSuccessful)
    {
        for (int i = 0; i < loadedCount; i++)
        {
            delete loadedCards[i];
        }

        pGrid->PrintErrorMessage(
            "Invalid grid file. Current grid preserved.");

        return;
    }

    // Clear the old grid only after successful loading
    pGrid->ClearAllCards();

    // Transfer the loaded cards into the grid
    for (int i = 0; i < loadedCount; i++)
    {
        if (!pGrid->AddCardToCell(loadedCards[i]))
        {
            for (int j = i; j < loadedCount; j++)
            {
                delete loadedCards[j];
            }

            pGrid->ClearAllCards();

            pGrid->PrintErrorMessage(
                "Unable to restore the grid.");

            return;
        }
    }

    pGrid->GetOutput()->PrintMessage(
        "Grid opened successfully.");
}

OpenGridAction::~OpenGridAction()
{
}

