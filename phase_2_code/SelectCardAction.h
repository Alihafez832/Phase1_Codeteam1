
#pragma once

#include "Action.h"

class SelectCardAction : public Action
{
private:
    CellPosition cardPosition;
    bool isValid;

public:
    SelectCardAction(ApplicationManager* pApp);

    virtual void ReadActionParameters();
    virtual void Execute();

    virtual ~SelectCardAction();
};


