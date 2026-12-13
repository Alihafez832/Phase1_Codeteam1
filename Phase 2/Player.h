#pragma once

#include "Grid.h"
#include "Cell.h"

class Player
{
	Cell * pCell;		   // pointer to the current Cell of the player

	const int playerNum;   // the player number (from 0 to MaxPlayerCount-1)
	                       // player number does NOT change after construction (const.)

	int lives;	     	   // current number of player lives
	int health;		       // current value of player's health
	int justRolledDiceNum; // the current dice number which is just rolled by the player
	bool extraRoll;
	bool skipNextRoll;
public:

	Player(Cell * pCell, int playerNum); // Constructor making any needed initializations

	// ====== Setters and Getters ======

	void SetCell(Cell * cell);		// A setter for the pCell
	Cell* GetCell() const;			// A getter for the pCell

	void SetLives(int lives);		// A setter for the lives
	int GetLives() const;			// a getter for the lives
	int GetHealth()const;
	void AddExtraLife(int amount = 1);
	void IncreaseHealth(int amount);
	///TODO: You can add setters and getters for data members here (if needed)
	int GetJustRolledDiceNum()const;
	void SetExtraRoll(bool value);
	bool HasExtraRoll()const;
	void SetSkipNextRoll(bool value);
	bool MustSkipNextRoll()const;
	// ====== Drawing Functions ======

	void Draw(Output* pOutput) const;			// Draws the Player's Circle on its current cell

	void ClearDrawing(Output* pOutput) const;	// Clears the Player's Circle from its current cell

	// ====== Game Functions ======
	void MoveToCell(Grid* pGrid, const CellPosition& destination);
	void Move(Grid * pGrid, int diceNumber);	// Moves the Player with the passed diceNumber 
	void Kill(Grid* pGrid); 
	void Reset(Grid* pGrid);
	void DecreaseHealth(Grid* pGrid, int amount);// and Applies the card's effect (if any) of the destination cell 
	
	void AppendPlayerInfo(string & playersInfo) const; // Appends player's info to the input string, 
	                                                   // for example: P0(health, lives)

};

