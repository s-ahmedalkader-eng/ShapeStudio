#pragma once
#include "shape.h"

class IrregularPolygon : public shape
{
private:
    Point points[20];
    int numPoints;
    int pw;

public:
    IrregularPolygon(Point pts[], int count, GfxInfo shapeGfxInfo);
    virtual void Draw(GUI* pUI) const override;
    virtual bool IsPointInside(int x, int y) const override;
    virtual shape* Duplicate() const override;
    virtual void Move(int x, int y) override;
};

