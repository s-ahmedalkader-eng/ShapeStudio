#pragma once

#include "operation.h"

// Load operation class
class opLoad : public operation
{
public:
    opLoad(controller* pCont);
    virtual void Execute();
};
