#include "Input.h"
#include "Output.h"
#include <string>

// Test code for Phase 1 Input, Output, and CellPosition classes.
int main()
{
    int x = 0, y = 0;
    Output* pOut = new Output();
    Input* pIn = pOut->CreateInput();

    pOut->PrintMessage("This demo tests Phase 1 classes. Click anywhere to start.");
    pIn->GetPointClicked(x, y);

    // TEST 1: The Output constructor draws the toolbar, grid, and status bar.
    pOut->PrintMessage("TEST 1: Toolbar, grid, and status bar are drawn. Click to continue.");
    pIn->GetPointClicked(x, y);

    // TEST 2: Output class.
    pOut->PrintMessage("TEST 2: Testing Output class. Click to continue.");
    pIn->GetPointClicked(x, y);

    // 2.1: Draw cells/cards and highlight cells 1 and 99.
    pOut->PrintMessage("2.1: Drawing cells with cards. Click to continue.");
    pIn->GetPointClicked(x, y);

    CellPosition card_ldr(0, 0);   // Cell 89
    CellPosition card_cel(0, 10);  // Cell 99
    CellPosition card_dic(8, 0);   // Cell 1
    CellPosition card_kng(8, 10);  // Cell 11
    CellPosition card_nyt(4, 5);   // Cell 50

    pOut->DrawCell(card_ldr, "LDR");
    pOut->DrawCell(card_cel, "CEL");
    pOut->DrawCell(card_dic, "DIC");
    pOut->DrawCell(card_kng, "KNG");
    pOut->DrawCell(card_nyt, "NYT");

    pOut->PrintMessage("Highlighting cells 1 and 99. Click to continue.");
    pIn->GetPointClicked(x, y);
    pOut->DrawCell(card_dic, "DIC", true);
    pOut->DrawCell(card_cel, "CEL", true);

    pOut->PrintMessage("Finished drawing cells/cards and highlighting. Click to continue.");
    pIn->GetPointClicked(x, y);

    // 2.2: Draw players (valid and invalid player numbers/positions).
    pOut->PrintMessage("2.2: Drawing players. Click to continue.");
    pIn->GetPointClicked(x, y);

    CellPosition player_pos1(8, 0);  // Cell 1
    CellPosition player_pos2(2, 18); // Invalid position
    CellPosition player_pos3(2, 5);  // Cell 72

    pOut->DrawPlayer(player_pos1, 0, UI.PlayerColors[0]);
    pOut->DrawPlayer(player_pos1, 1, UI.PlayerColors[1]);
    pOut->DrawPlayer(player_pos1, 2, UI.PlayerColors[2]);
    pOut->DrawPlayer(player_pos1, 3, UI.PlayerColors[3]);
    pOut->DrawPlayer(player_pos2, 0, UI.PlayerColors[0]);
    pOut->DrawPlayer(player_pos3, 1, UI.PlayerColors[1]);
    pOut->DrawPlayer(player_pos3, 5, UI.PlayerColors[1]);  // Invalid player number
    pOut->DrawPlayer(player_pos3, -1, UI.PlayerColors[1]); // Invalid player number


    pOut->PrintMessage("Finished drawing players. Click to continue.");
    pIn->GetPointClicked(x, y);

    // TEST 3: Input class, part 1.
    pOut->PrintMessage("TEST 3: Testing Input class. Click to continue.");
    pIn->GetPointClicked(x, y);

    // 3.1: GetInteger.
    pOut->PrintMessage("3.1: GetInteger test. Click to continue.");
    pIn->GetPointClicked(x, y);

    int enteredInteger = pIn->GetInteger(pOut);
    pOut->PrintMessage("You Entered: " + to_string(enteredInteger));
    pIn->GetPointClicked(x, y);

    pOut->PrintMessage("Finished GetInteger test. Click to continue.");
    pIn->GetPointClicked(x, y);

    // 3.2: GetCellClicked, five trials.
    pOut->PrintMessage("3.2: GetCellClicked test (5 clicks). Click to continue.");
    pIn->GetPointClicked(x, y);
    for (int i = 0; i < 5; ++i)
    {
        CellPosition clickedCell = pIn->GetCellClicked();
        pOut->PrintMessage("Click " + to_string(i + 1) + ": vCell = " +
            to_string(clickedCell.VCell()) + ", hCell = " +
            to_string(clickedCell.HCell()));
    }

    pOut->PrintMessage("Finished GetCellClicked test. Click to continue.");
    pIn->GetPointClicked(x, y);


    // 3.3: GetString.
    pOut->PrintMessage("3.3: GetString test. Click to continue.");
    pIn->GetPointClicked(x, y);
    string enteredString = pIn->GetString(pOut);
    pOut->ClearStatusBar();
    pOut->PrintMessage("You Entered: " + enteredString);

    pOut->PrintMessage("Finished GetString test. Click to continue.");
    pIn->GetPointClicked(x, y);

    // TEST 4: CellPosition class.
    pOut->PrintMessage("TEST 4: Testing CellPosition class. Click to continue.");
    pIn->GetPointClicked(x, y);

    // 4.1: SetVCell validation, five trials.
    pOut->PrintMessage("4.1: SetVCell test (5 values). Click to continue.");
    pIn->GetPointClicked(x, y);
    CellPosition cellpos_1(0, 0);
    for (int i = 0; i < 5; ++i)
    {
        int v = pIn->GetInteger(pOut);
        bool valid = cellpos_1.SetVCell(v);
        pOut->PrintMessage(string(valid ? "Valid input. " : "Invalid input. ") +
            "Now the vCell = " + to_string(cellpos_1.VCell()));
        pIn->GetPointClicked(x, y);
    }

    // 4.1: SetHCell validation, five trials.
    pOut->PrintMessage("SetHCell test (5 values). Click to continue.");
    pIn->GetPointClicked(x, y);
    for (int i = 0; i < 5; ++i)
    {
        int h = pIn->GetInteger(pOut);
        bool valid = cellpos_1.SetHCell(h);
        pOut->PrintMessage(string(valid ? "Valid input. " : "Invalid input. ") +
            "Now the hCell = " + to_string(cellpos_1.HCell()));
        pIn->GetPointClicked(x, y);
    }

    pOut->PrintMessage("Finished setters validation test. Click to continue.");
    pIn->GetPointClicked(x, y);


    // 4.2: GetCellNumFromPosition / GetCellNum, five trials.
    pOut->PrintMessage("4.2: GetCellNumFromPosition test (5 positions). Click to continue.");
    pIn->GetPointClicked(x, y);
    for (int i = 0; i < 5; ++i)
    {
        pOut->PrintMessage("Enter vCell:");
        int v = pIn->GetInteger(pOut);
        pOut->PrintMessage("Enter hCell:");
        int h = pIn->GetInteger(pOut);
        CellPosition enteredPosition(v, h);
        pOut->PrintMessage("Cell number = " + to_string(enteredPosition.GetCellNum()));
        pIn->GetPointClicked(x, y);
    }

    pOut->PrintMessage("Finished GetCellNumFromPosition test. Click to continue.");
    pIn->GetPointClicked(x, y);

    // 4.3: GetCellPositionFromNum, five trials.
    pOut->PrintMessage("4.3: GetCellPositionFromNum test (5 cell numbers). Click to continue.");
    pIn->GetPointClicked(x, y);
    for (int i = 0; i < 5; ++i)
    {
        int cellNum = pIn->GetInteger(pOut);
        CellPosition convertedPosition(cellNum);
        pOut->PrintMessage("vCell = " + to_string(convertedPosition.VCell()) +
            ", hCell = " + to_string(convertedPosition.HCell()));
        pIn->GetPointClicked(x, y);
    }

    pOut->PrintMessage("Finished GetCellPositionFromNum test. Click to continue.");
    pIn->GetPointClicked(x, y);


    // TEST 5: User actions. Only actions declared in DEFS.h/UI_Info.h are tested here.
    pOut->PrintMessage("TEST 5: Detect user actions. Click an action in the toolbar.");
    ActionType actType;
    do
    {
        actType = pIn->GetUserAction();
        switch (actType)
        {
        case ADD_CARD:
            pOut->PrintMessage("Action: ADD_CARD. Click anywhere.");
            break;
        case Select_Card:
            pOut->PrintMessage("Action: Select_Card. Click anywhere.");
            break;
        case Copy_Card:
            pOut->PrintMessage("Action: Copy_Card. Click anywhere.");
            break;
        case Paste_Card:
            pOut->PrintMessage("Action: Paste_Card. Click anywhere.");
            break;
        case Delete_Card:
            pOut->PrintMessage("Action: Delete_Card. Click anywhere.");
            break;
        case Move_Card:
            pOut->PrintMessage("Action: Move_Card. Click anywhere.");
            break;
        case Shuffle_Card:
            pOut->PrintMessage("Action: Shuffle_Card. Click anywhere.");
            break;
        case Save_Grid:
            pOut->PrintMessage("Action: Save_Grid. Click anywhere.");
            break;
        case Open_Grid:
            pOut->PrintMessage("Action: Open_Grid. Click anywhere.");
            break;

        case EXIT:
            break;

        case TO_PLAY_MODE:
            pOut->CreatePlayModeToolBar();
            pOut->PrintPlayersInfo("Players: 1   2   3   4");
            pOut->PrintMessage("Action: TO_PLAY_MODE. Click anywhere.");
            break;

        case ROLL_DICE:
            pOut->PrintMessage("Action: ROLL_DICE. Click anywhere.");
            break;
        case Input_Dice_Value:
            pOut->PrintMessage("Action: Input_Dice_Value. Click anywhere.");
            break;
        case New_Game:
            pOut->PrintMessage("Action: New_Game. Click anywhere.");
            break;

        case TO_DESIGN_MODE:
            pOut->PrintMessage("Action: TO_DESIGN_MODE. Click anywhere.");
            pOut->CreateDesignModeToolBar();
            break;

        case EMPTY:
            pOut->PrintMessage("Action: EMPTY (toolbar area). Click anywhere.");
            break;

        case GRID_AREA:
            pOut->PrintMessage("Action: GRID_AREA. Click anywhere.");
            break;

        case STATUS:
            pOut->PrintMessage("Action: STATUS (status bar). Click anywhere.");
            break;
        }
    } while (actType != EXIT);


    // Exit.
    pOut->PrintMessage("Action: EXIT. Test finished; click anywhere to close.");
    pIn->GetPointClicked(x, y);


    delete pIn;
    delete pOut;
    return 0;
}
