
#pragma once

#include "Action.h"

class MoveCardAction : public Action
{
private:
    CellPosition destination;
    bool isValid;

public:
    MoveCardAction(ApplicationManager* pApp);

    virtual void ReadActionParameters();
    virtual void Execute();

    virtual ~MoveCardAction();
};

