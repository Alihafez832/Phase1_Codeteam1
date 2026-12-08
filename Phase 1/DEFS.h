#ifndef DEFS_H
#define DEFS_H

#include "CMUgraphicsLib\CMUgraphics.h"

// This file contains some global constants and definitions to be used in the project.

enum ActionType // The actions supported (add more as needed)
{
	//  [1] Actions of Design Mode  =========================
	
	ADD_CARD,		// Add Card Action	
	Select_Card,
	Copy_Card,
	Paste_Card,
	Delete_Card,
	Move_Card,
	Shuffle_Card,
	Save_Grid,
	Open_Grid,
	///TODO: Add more action types of Design Mode

	EXIT,			// Exit Application
	TO_PLAY_MODE,	// Go to Play Mode

	//  [2] Actions of Play Mode    =========================

	ROLL_DICE,		// Roll Dice Action
	Input_Dice_Value,
	New_Game,

	///TODO: Add more action types of Play Mode

	TO_DESIGN_MODE,	// Go to Design Mode
	EXIT_PLAY,
	//  [3] Others

	EMPTY,				// Empty Area in ToolBar (NOT inside any action icon)
	GRID_AREA,			// Inside Grid Area
	STATUS 				// Inside StatusBar Area
};

#endif