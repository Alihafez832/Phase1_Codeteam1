
#include "AddCardAction.h"
#include "Grid.h"
#include "Input.h"
#include "Output.h"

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

AddCardAction::AddCardAction(ApplicationManager* pApp)
    : Action(pApp)
{
    isValid = false;
}

void AddCardAction::ReadActionParameters()
{
    isValid = false;

    Grid* pGrid = pManager->GetGrid();
    Input* pInput = pGrid->GetInput();
    Output* pOutput = pGrid->GetOutput();

    pOutput->PrintMessage("Enter the card code:");
    cardCode = pInput->GetString(pOutput);

    if (cardCode.empty())
    {
        pOutput->ClearStatusBar();
        return;
    }

    if (cardCode != "LDR" &&
        cardCode != "SNK" &&
        cardCode != "CEL" &&
        cardCode != "CRD" &&
        cardCode != "MOV" &&
        cardCode != "DIC" &&
        cardCode != "BNS" &&
        cardCode != "KNG" &&
        cardCode != "QUN" &&
        cardCode != "ROK" &&
        cardCode != "NYT")
    {
        pGrid->PrintErrorMessage(
            "Invalid card code. Click to continue.");
        return;
    }

    pOutput->PrintMessage("Click on the card cell:");
    cardPosition = pInput->GetCellClicked();

    if (!cardPosition.IsValidCell())
    {
        pGrid->PrintErrorMessage(
            "Invalid cell. Click to continue.");
        return;
    }

    int cellNum = cardPosition.GetCellNum();

    if (cellNum == 1 || cellNum == 99)
    {
        pGrid->PrintErrorMessage(
            "Cards are not allowed in cells 1 and 99.");
        return;
    }

    if (pGrid->GetCardInCell(cardPosition) != NULL)
    {
        pGrid->PrintErrorMessage(
            "This cell already contains a card.");
        return;
    }

    if (cardCode == "KNG" &&
        pGrid->CountCardsByCode("KNG") >= 2)
    {
        pGrid->PrintErrorMessage(
            "Maximum two King cards are allowed.");
        return;
    }

    isValid = true;
}

void AddCardAction::Execute()
{
    ReadActionParameters();

    if (!isValid)
        return;

    Grid* pGrid = pManager->GetGrid();
    Card* pCard = NULL;

    if (cardCode == "LDR")
        pCard = new Card_LDR(cardPosition);

    else if (cardCode == "SNK")
        pCard = new Card_SNK(cardPosition);

    else if (cardCode == "CEL")
        pCard = new Card_CEL(cardPosition);

    else if (cardCode == "CRD")
        pCard = new Card_CRD(cardPosition);

    else if (cardCode == "MOV")
        pCard = new Card_MOV(cardPosition);

    else if (cardCode == "DIC")
        pCard = new Card_DIC(cardPosition);

    else if (cardCode == "BNS")
        pCard = new Card_BNS(cardPosition);

    else if (cardCode == "KNG")
        pCard = new Card_KNG(cardPosition);

    else if (cardCode == "QUN")
        pCard = new Card_QUN(cardPosition);

    else if (cardCode == "ROK")
        pCard = new Card_ROK(cardPosition);

    else if (cardCode == "NYT")
        pCard = new Card_NYT(cardPosition);

    if (pCard == NULL)
        return;

    if (!pCard->IsValidPosition(cardPosition))
    {
        delete pCard;

        pGrid->PrintErrorMessage(
            "This card cannot be placed in this cell.");

        return;
    }

    pCard->ReadCardInputs(pGrid);

    if (!pGrid->AddCardToCell(pCard))
    {
        delete pCard;

        pGrid->PrintErrorMessage(
            "Unable to add the card.");

        return;
    }

    pGrid->GetOutput()->PrintMessage(
        "Card added successfully.");
}

AddCardAction::~AddCardAction()
{
}



