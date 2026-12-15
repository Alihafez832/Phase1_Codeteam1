
#pragma once

#include "Action.h"

class ShuffleCardAction : public Action
{
private:
    CellPosition destination;
    bool isValid;

public:
    ShuffleCardAction(ApplicationManager* pApp);

    virtual void ReadActionParameters();
    virtual void Execute();

    virtual ~ShuffleCardAction();
};

