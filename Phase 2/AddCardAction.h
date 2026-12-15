#pragma once

#include "Action.h"

class AddCardAction : public Action
{
private:
    string cardCode;
    CellPosition cardPosition;
    bool isValid;

public:
    AddCardAction(ApplicationManager* pApp);

    virtual void ReadActionParameters();
    virtual void Execute();

    virtual ~AddCardAction();
};


