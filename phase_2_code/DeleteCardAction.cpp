#include "DeleteCardAction.h"

#include "Grid.h"
#include "Input.h"
#include "Output.h"
#include "Card.h"

DeleteCardAction::DeleteCardAction(ApplicationManager *pApp) : Action(pApp)
{
	// Initializes the pManager pointer of Action with the passed pointer
	isValid = false;
}

DeleteCardAction::~DeleteCardAction()
{
}

void DeleteCardAction::ReadActionParameters()
{
	// 1- Get a Pointer to the Grid and the Input / Output Interfaces
	Grid * pGrid = pManager->GetGrid();
	Input * pInput = pGrid->GetInput();
	Output * pOutput = pGrid->GetOutput();

	// 2- Read the "cardPosition" parameter (the cell of the card to delete)
	pOutput->PrintMessage("Delete Card: Click on the cell of the card you want to delete ...");
	cardPosition = pInput->GetCellClicked();

	// 3- Validate: the click must be on a valid cell
	if (!cardPosition.IsValidCell())
	{
		pGrid->PrintErrorMessage("Error: Invalid cell! Click to continue ...");
		isValid = false;
		return;
	}

	// 4- Validate: the cell must contain a card
	if (pGrid->GetCardInCell(cardPosition) == NULL)
	{
		pGrid->PrintErrorMessage("Error: This cell has no card to delete! Click to continue ...");
		isValid = false;
		return;
	}

	isValid = true;
	pOutput->ClearStatusBar();
}

void DeleteCardAction::Execute()
{
	// 1- The first line of any Action Execution is to read its parameters first
	ReadActionParameters();

	// 2- If the parameters are not valid, do nothing
	if (!isValid)
		return;

	Grid * pGrid = pManager->GetGrid();

	// 3- Get the card pointer BEFORE removing it from the cell
	Card * pCard = pGrid->GetCardInCell(cardPosition);

	// 4- If the clipboard points to this same card, clear it (so Paste won't use a deleted card)
	if (pGrid->GetClipboard() == pCard)
		pGrid->SetClipboard(NULL);

	// 5- Remove the card from its cell (sets the cell's pCard to NULL)
	pGrid->RemoveCardFromCell(cardPosition);

	// 6- Deallocate the card object
	delete pCard;

	// 7- Tell the user
	pGrid->GetOutput()->PrintMessage("Card deleted successfully.");

	// Note: ApplicationManager calls UpdateInterface() after each action,
	//       so the cell will be redrawn empty automatically
}
