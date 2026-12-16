#pragma once

#include "Action.h"

class DeleteCardAction : public Action
{
	// [Action Parameters]
	CellPosition cardPosition; // the cell position of the card to delete
	bool isValid;              // true only if the clicked cell is valid AND has a card

	// Note: These parameters should be read in ReadActionParameters()

public:
	DeleteCardAction(ApplicationManager *pApp); // A Constructor

	virtual void ReadActionParameters(); // Reads the cell position of the card to delete
	                                     // and validates that the cell has a card

	virtual void Execute(); // Removes the card from its cell and deallocates it

	virtual ~DeleteCardAction(); // A Virtual Destructor
};
