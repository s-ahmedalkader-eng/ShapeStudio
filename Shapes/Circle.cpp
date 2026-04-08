#include "Circle.h"
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

// Utility to convert color name string to CMU color
color convertToColor(const string& colorName)
{
    if (colorName == "BLACK")  return BLACK;
    if (colorName == "WHITE")  return WHITE;
    if (colorName == "RED")    return RED;
    if (colorName == "GREEN")  return GREEN;
    if (colorName == "BLUE")   return BLUE;
    if (colorName == "YELLOW") return YELLOW;
    return BLACK; // Default fallback
}

Circle::Circle(Point c, int r, GfxInfo shapeGfxInfo, int Pinwidth) : shape(shapeGfxInfo)
{
    center = c;
    radius = r;
    pw = Pinwidth;
}

Circle::~Circle() {}

void Circle::Draw(GUI* pUI) const
{
    pUI->DrawCircle(center, radius, ShpGfxInfo, pw);
}

bool Circle::IsPointInside(int x, int y) const
{
    int dx = x - center.x;
    int dy = y - center.y;
    return (dx * dx + dy * dy) <= (radius * radius);
}

void Circle::Rotate() {}

void Circle::Resize(double ratio)
{
    radius = radius * ratio;
}

shape* Circle::Duplicate() const
{
    return new Circle(*this);
}

void Circle::Move(int newX, int newY)
{
    center.x = newX;
    center.y = newY;
}

void Circle::Load(ifstream& in)
{
    in >> center.x >> center.y >> radius;

    string drawColor, fillColor;
    int borderWidth;
    in >> drawColor >> fillColor >> borderWidth;

    ShpGfxInfo.DrawClr = convertToColor(drawColor);

    if (fillColor == "NO_FILL")
    {
        ShpGfxInfo.isFilled = false;
    }
    else
    {
        ShpGfxInfo.isFilled = true;
        ShpGfxInfo.FillClr = convertToColor(fillColor);
    }

    ShpGfxInfo.BorderWdth = borderWidth;
    ShpGfxInfo.isSelected = false;
}
