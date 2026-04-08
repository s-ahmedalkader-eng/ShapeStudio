#pragma once
#include "shape.h"
#include <fstream>

class Circle : public shape
{
private:
    Point center;
    int radius;
    int pw;

public:
    Circle(Point c, int r, GfxInfo shapeGfxInfo, int Pinwidth);
    virtual ~Circle();

    virtual void Draw(GUI* pUI) const override;
    virtual bool IsPointInside(int x, int y) const override;
    virtual void Resize(double ratio) override;
    virtual shape* Duplicate() const override;
    virtual void Move(int newX, int newY) override;
    virtual void Load(ifstream& in) override;

    virtual void Rotate() override; //  THIS FIXES THE “Rotate not declared” ERROR
};
