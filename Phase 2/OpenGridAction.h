
#pragma once

#include "Action.h"
#include <string>

class Card;

class OpenGridAction : public Action
{
private:
    string fileName;
    bool isValid;

    Card* CreateCard(
        const string& code,
        const CellPosition& position);

public:
    OpenGridAction(ApplicationManager* pApp);

    virtual void ReadActionParameters();
    virtual void Execute();

    virtual ~OpenGridAction();
};

