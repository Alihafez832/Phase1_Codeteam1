#include "ApplicationManager.h"
#include "DeleteCardAction.h"
#include "Grid.h"
#include "AddCardAction.h"
#include "RollDiceAction.h"
#include "NewGameAction.h"
#include "InputDiceValueAction.h"
#include "SwitchToPlayModeAction.h"
#include "SwitchToDesignModeAction.h"
#include "SelectCardAction.h"
#include "CopyCardAction.h"
#include "PasteCardAction.h"
#include "MoveCardAction.h"
#include "ShuffleCardAction.h"
#include "SaveGridAction.h"
#include "OpenGridAction.h"
///TODO: Add #include for all action types

ApplicationManager::ApplicationManager()
{
	// Create Input, output and Grid
	pOutput = new Output();
	pInput = pOutput->CreateInput();
	pGrid = new Grid(pInput, pOutput);
}

////////////////////////////////////////////////////////////////////////////////////k

ApplicationManager::~ApplicationManager()
{
	delete pGrid;
}

//==================================================================================//
//								Interface Management Functions						//
//==================================================================================//

Grid * ApplicationManager::GetGrid() const
{
	return pGrid;
}

void ApplicationManager::UpdateInterface() const
{
	pGrid->UpdateInterface();
}

//==================================================================================//
//								Actions Related Functions							//
//==================================================================================//

ActionType ApplicationManager::GetUserAction() const
{
	// Ask the input to get the action from the user.
	return pInput->GetUserAction();
}

////////////////////////////////////////////////////////////////////////////////////

// Creates an action and executes it
void ApplicationManager::ExecuteAction(ActionType ActType) 
{
	Action* pAct = NULL;

	// According to Action Type, create the corresponding action object
	switch (ActType)
	{

	case ADD_CARD:
		// create an object of AddCardAction here
		pAct = new AddCardAction(this);
		break;

	case Select_Card:
		pAct = new SelectCardAction(this);
		break;
	
	case Copy_Card:
		pAct = new CopyCardAction(this);
		break;

	case Paste_Card:
		pAct = new PasteCardAction(this);
		break;
	case Move_Card:
		pAct = new MoveCardAction(this);
		break;

	case Shuffle_Card:
		pAct = new ShuffleCardAction(this);
		break;
	case Save_Grid:
		pAct = new SaveGridAction(this);
		break;

	case Open_Grid:
		pAct = new OpenGridAction(this);
		break;
	
	case EXIT:
		break;

	case TO_PLAY_MODE:
		pAct = new SwitchToPlayModeAction(this);
		break;

	case ROLL_DICE:
		// create an object of RollDiceAction here
		pAct = new RollDiceAction(this);
		break;
	case Input_Dice_Value:
		pAct = new InputDiceValueAction(this);
		break;
	case New_Game:
		pAct = new NewGameAction(this);
		break;
	case TO_DESIGN_MODE:
		pAct = new SwitchToDesignModeAction(this);
		break;

		

		///TODO: Add a case for EACH Action type in the Design mode or Play mode
	case Delete_Card:
			pAct = new DeleteCardAction(this);
			break;

	case STATUS:	// a click on the status bar ==> no action
		return;
	}

	// Execute the created action
	if(pAct != NULL)
	{
		pAct->Execute(); // Execute
		delete pAct;	 // Action is not needed any more after executing ==> delete it
		pAct = NULL;
	}
}
