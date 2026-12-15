
#pragma once

#include "Action.h"

class PasteCardAction : public Action
{
private:
    CellPosition destination;
    bool isValid;

public:
    PasteCardAction(ApplicationManager* pApp);

    virtual void ReadActionParameters();
    virtual void Execute();

    virtual ~PasteCardAction();
};


