#pragma once
#include <fstream>

#include "UI_Info.h"
#include "DEFS.h"
#include "Input.h"
#include "Output.h"
#include "CellPosition.h"

// forward declarations (the includes are in the cpp)
class Cell;
class Card;
class Player;
class ChessCard;
class Grid
{
	Output * pOutput;   // A pointer to the Output object
	Input * pInput;     // A pointer to the Input object

	Cell * cellList[NumVerticalCells][NumHorizontalCells];  // An array of "Pointers" to All Cells of the Grid Cells
															// We make it array of pointers not objects because
															// there are NO default constructor for class Cell

	CellPosition selectedCardPosition;

	Player* playerList[MaxPlayerCount]; // An array of "Pointers" to the Players of the Game (MaxPlayerCount Players)
	int currPlayerNumber;   // The player number that has the turn to play 
							// currPlayerNumber is: from 0 to MaxPlayerCount - 1

	Card * clipboard;	   // This is used in general in copy/cut/paste card (should be set in copy/cut and got in paste)

	bool endGame;	       // A boolean indicating if the Game is ended or not (a player reaches the end cell of the grid or not)

public:

	Grid(Input * pInput, Output * pOutput);	  // Gives the Grid a Pointer to the Output Object and the Input Object
										      // and makes any needed initializations

	// ========= Adding or Removing Cards to Cells =========

	bool AddCardToCell(Card * pNewCard);		 // Adds a Card to the Cell of its "position" data member
	                                             // only if the Cell does NOT already contain an object, 
	                                             // otherwise return false and don't add

	void RemoveCardFromCell(const CellPosition & pos); // Removes the Card of the Cell of the passed "position"

	Card* GetCardInCell(const CellPosition& pos) const;
	void UpdatePlayerCell(Player * player, const CellPosition & newPosition); // Update the player's pCell with the cellList's Cell pointer of the "newPosition",
	Card* GetNextCard(const CellPosition& pos)const;						// Clears the player's circle from the previous cell
	Card* GetPreviousCard(const CellPosition& pos)const;					// and  Draws it in the new cell

	// ========= Setters and Getters Functions =========

	Input * GetInput() const;	// Gets a Pointer to the Input
	Output * GetOutput() const; // Gets a Pointer to the Output 

	void SetClipboard(Card * card);  // A setter to be used in copy/cut (in order NOT to break class responsibilities)
	Card * GetClipboard() const;	 // A getter to be used in paste (in order NOT to break class responsibilities)

	void SetEndGame(bool endGame);	 // A setter for endGame data member
	bool GetEndGame() const;		 // A getter for endGame data member

	void AdvanceCurrentPlayer();     // Increments the currPlayerNum and if reaches MaxPlayerCount reset to 0 (using %)
	void Reset();
	///TODO: add any needed setter/getter "EXCEPT" ANY setters or getters of "cellList" or "playerList" (Forbidden for class Responsibilities)

	// ========= Other Getters =========
	
	Player* GetPlayerAtCell(const CellPosition& position,const Player* currentPlayer) const;
	Player * GetCurrentPlayer() const;	// Gets a Pointer to the Current Player	                                    
	void HighlightCardRange(ChessCard* pCard);
	void ClearHighlights();
	int GetPlayersInCardRange(ChessCard* pCard, Player* players[]) const;
	// ========= User Interface Functions =========

	void UpdateInterface() const;		// It Updates the Grid according to the last state of the game
	                                    // In Design mode, it draws all cells/cards THEN all players
	                                    // In Play mode, it only draws the player's info on the right side of the toolbar
	                                    // Note: UpdatePlayerCell() function --> already update drawing players in Play Mode
	                                    //       and the cards positions do NOT change already in Play Mode

	void PrintErrorMessage(string msg); // Prints an error message on statusbar, Waits for mouse click then clears statusbar
									    // We added this function once here because it is used many times by other classes

	void SetSelectedCard(const CellPosition& pos);

	Card* GetSelectedCard() const;

	CellPosition GetSelectedCardPosition() const;

	void ClearSelection();

	int CountCardsByCode(const string& code) const;

	int GetCardCount() const;

	void SaveAll(ofstream& OutFile) const;

	void ClearAllCards();

	~Grid(); // A destructor for any needed deallcations
};

