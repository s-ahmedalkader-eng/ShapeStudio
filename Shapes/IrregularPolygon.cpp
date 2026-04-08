#include "IrregularPolygon.h"
#include "../GUI/GUI.h"

IrregularPolygon::IrregularPolygon(Point pts[], int count, GfxInfo shapeGfxInfo)
    : shape(shapeGfxInfo), numPoints(count)
{
    for (int i = 0; i < count; ++i)
        points[i] = pts[i];
}

void IrregularPolygon::Draw(GUI* pUI) const
{
    pUI->DrawPolygon(points, numPoints, ShpGfxInfo, 3);  // '3' is border width
}

bool IrregularPolygon::IsPointInside(int x, int y) const
{
    // Simplified, treat as bounding box (not accurate)
    return false;
}

shape* IrregularPolygon::Duplicate() const
{
    return new IrregularPolygon(*this);
}

void IrregularPolygon::Move(int x, int y)
{
    // Simple translation by first point diff (you can enhance later)
    int dx = x - points[0].x;
    int dy = y - points[0].y;
    for (int i = 0; i < numPoints; i++)
    {
        points[i].x += dx;
        points[i].y += dy;
    }
}
