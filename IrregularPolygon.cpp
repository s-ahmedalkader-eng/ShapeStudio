#include "IrregularPolygon.h"

IrregularPolygon::IrregularPolygon(Point* arr, int count, GfxInfo gfx, int pinW)
    : shape(gfx)
{
    numPoints = (count > MAX_POINTS) ? MAX_POINTS : count;
    for (int i = 0; i < numPoints; ++i)
        points[i] = arr[i];
    pw = pinW;
}

void IrregularPolygon::Draw(GUI* pUI) const
{
    for (int i = 0; i < numPoints - 1; ++i)
        pUI->DrawLINE(points[i], points[i + 1], ShpGfxInfo);

    // Close the shape
    pUI->DrawLINE(points[numPoints - 1], points[0], ShpGfxInfo);
}

bool IrregularPolygon::IsPointInside(int x, int y) const
{
    return false; // optional
}

shape* IrregularPolygon::Duplicate() const
{
    return new IrregularPolygon(points, numPoints, ShpGfxInfo, pw);
}

void IrregularPolygon::Move(int dx, int dy)
{
    for (int i = 0; i < numPoints; ++i)
    {
        points[i].x += dx;
        points[i].y += dy;
    }
}

void IrregularPolygon::Resize(double factor)
{
    Point center = points[0];
    for (int i = 0; i < numPoints; ++i)
    {
        points[i].x = center.x + (points[i].x - center.x) * factor;
        points[i].y = center.y + (points[i].y - center.y) * factor;
    }
}
