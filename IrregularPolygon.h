#pragma once
#include "shape.h"

#define MAX_POINTS 20

class IrregularPolygon : public shape
{
private:
    Point points[MAX_POINTS];
    int numPoints;
    int pw;

public:
    IrregularPolygon(Point* arr, int count, GfxInfo gfx, int pinW);
    virtual void Draw(GUI* pUI) const;
    virtual bool IsPointInside(int x, int y) const;
    virtual shape* Duplicate() const;
    virtual void Move(int dx, int dy);
    virtual void Resize(double factor);
};
