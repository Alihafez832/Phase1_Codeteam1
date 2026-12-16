
#pragma once

#include "Action.h"
#include <string>

class SaveGridAction : public Action
{
private:
    string fileName;
    bool isValid;

public:
    SaveGridAction(ApplicationManager* pApp);

    virtual void ReadActionParameters();
    virtual void Execute();

    virtual ~SaveGridAction();
};
