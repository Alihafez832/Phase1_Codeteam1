#include "Input.h"

#include "Output.h"

//======================================================================================//
//								General Functions									    //
//======================================================================================//

Input::Input(window* pW) 
{
	pWind = pW; // point to the passed window
}

////////////////////////////////////////////////////////////////////////////////////////// 

void Input::GetPointClicked(int &x, int &y) const
{
	pWind->WaitMouseClick(x, y); // Note: x and y of WaitMouseClick are sent by reference
}

////////////////////////////////////////////////////////////////////////////////////////// 

string Input::GetString(Output *pO) const 
{
	string Label;
	char Key;
	while(1)
	{
		pWind->WaitKeyPress(Key);
		if(Key == 27 )	// ESCAPE key is pressed
			return "";	// returns nothing as user has cancelled label
		if(Key == 13 )	// ENTER key is pressed
			return Label;
		if((Key == 8) && (Label.size() >= 1))	// BackSpace is pressed
			Label.resize(Label.size() -1 );			
		else
			Label += Key;
		if (pO)
			pO->PrintMessage(Label);
	}
}

////////////////////////////////////////////////////////////////////////////////////////// 

int Input::GetInteger(Output *pO) const 
{
	///TODO: implement the GetInteger function as described in Input.h file 
	//       using function GetString() defined above and function stoi()

	string r = GetString(pO);

	if (r.empty())                 // Esc pressed or nothing typed
		return -1;

	int start = (r[0] == '-') ? 1 : 0;   // allow a minus sign at the start
	if (start == (int)r.size() || r.size() - start > 9)   // only "-" or too long
		return -1;

	for (int i = start; i < (int)r.size(); i++)
		if (r[i] < '0' || r[i] > '9')    // any non-digit -> invalid
			return -1;

	// Note: stoi(s) converts string s into its equivalent integer (for example, "55" is converted to 55)
	return stoi(r);

}

//======================================================================================//
//								Game  Functions									        //
//======================================================================================//

ActionType Input::GetUserAction() const
{	
	int x = -1, y = -1;
	GetPointClicked(x, y); 

	//  ============ GUI in the Design mode ============
	if ( UI.InterfaceMode == MODE_DESIGN )	
	{
		// [1] If user clicks on the Toolbar
		if ( y >= 0 && y < UI.ToolBarHeight)
		{	
			// Check which Menu item was clicked
			// ==> This assumes that menu items are lined up horizontally <==

			int ClickedItemOrder = (x / UI.MenuItemWidth);

			// Divide x coord of the point clicked by the menu item width (integer division)
			// If division result is 0 ==> first item is clicked, if 1 ==> 2nd item and so on

			switch (ClickedItemOrder)
			{
			case ITM_ADD_CARD: return ADD_CARD;
			case ITM_Select_Card: return Select_Card;
			case ITM_Copy_Card: return Copy_Card;
			case ITM_Paste_Card: return Paste_Card;
			case ITM_Delete_Card: return Delete_Card;
			case ITM_Move_Card: return Move_Card;
			case ITM_Shuffle_Card: return Shuffle_Card;
			case ITM_Save_Grid: return Save_Grid;
			case ITM_Open_Grid: return Open_Grid;
			case ITM_EXIT: return EXIT;
			case ITM_SWITCH_TO_PLAY_MODE: return TO_PLAY_MODE;

			///TODO: Add cases for the other items of Design Mode

			default: return EMPTY;	// A click on empty place in toolbar
			}
		}

		// [2] User clicks on the grid area
		if ( (y >= UI.ToolBarHeight) && (y < UI.height - UI.StatusBarHeight))
		{
			return GRID_AREA;	
		}

		// [3] User clicks on the status bar
		return STATUS;
	}

	// ============ GUI in the Play mode ============
	else
	{
		if (y >= 0 && y < UI.ToolBarHeight)
		{
			int ClickedItemOrder = (x / UI.MenuItemWidth);
			switch (ClickedItemOrder)
			{
			case ITM_ROLL_DICE: return ROLL_DICE;
			case ITM_Input_Dice_Value: return Input_Dice_Value;
			case ITM_New_Game:return New_Game;
			case ITM_SWITCH_TO_DESIGN_MODE: return TO_DESIGN_MODE;
			case ITM_EXIT_PLAY : return EXIT;
			default: return EMPTY;
			}
		}
		if ((y >= UI.ToolBarHeight) && (y < UI.height - UI.StatusBarHeight))
			return GRID_AREA;
		
		     return STATUS;
		}
	}			///TODO:
		// perform checks similar to Design mode checks above for the Play Mode
		// and return the corresponding ActionType

		// just for now ==> This should be updated
////////////////////////////////////////////////////////////////////////////////////////// 

CellPosition Input::GetCellClicked() const
{
	int x,y;
	pWind->WaitMouseClick(x, y);	// Get the coordinates of the user click

	CellPosition cellPos;

	if (y >= UI.ToolBarHeight && y < (UI.height - UI.StatusBarHeight))
	{
		cellPos.SetHCell(x / UI.CellWidth);
		cellPos.SetVCell((y - UI.ToolBarHeight) / UI.CellHeight);
		if (cellPos.IsValidCell() == false) {
			cellPos.SetHCell(-1);
			cellPos.SetVCell(-1);
		}
	}
			///TODO: SetHCell and SetVCell of the object cellPost appropriately
			//       using the coordinates x, y and the appropriate variables of the UI_Info Object (UI)
	return cellPos;
}

////////////////////////////////////////////////////////////////////////////////////////// 

bool Input::GetCellClickedOrQuit(
	CellPosition& cellPos) const
{
	int x, y;
	char key;

	cellPos = CellPosition();

	while (true)
	{
		if (pWind->GetKeyPress(key) != NO_KEYPRESS)
		{
			if (key == 'q' || key == 'Q')
				return false;
		}

		if (pWind->GetMouseClick(x, y) != NO_CLICK)
		{
			if (x >= 0 &&
				x < NumHorizontalCells * UI.CellWidth &&
				y >= UI.ToolBarHeight &&
				y < UI.ToolBarHeight +
				NumVerticalCells * UI.CellHeight)
			{
				cellPos.SetHCell(x / UI.CellWidth);

				cellPos.SetVCell(
					(y - UI.ToolBarHeight) /
					UI.CellHeight);
			}

			return true;
		}
	}
}
