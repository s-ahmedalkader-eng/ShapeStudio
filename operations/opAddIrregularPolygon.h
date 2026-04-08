#pragma once
#include "operation.h"

class opAddIrregularPolygon : public operation
{
public:
    opAddIrregularPolygon(controller* pCont);
    virtual void Execute();
};
