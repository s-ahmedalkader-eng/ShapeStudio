#include "opAddIrregularPolygon.h"
#include "../controller.h"
#include "../GUI/GUI.h"
#include "../Shapes/IrregularPolygon.h"  // Create this shape class

opAddIrregularPolygon::opAddIrregularPolygon(controller* pCont) : operation(pCont) {}

void opAddIrregularPolygon::Execute()
{
    GUI* pUI = pControl->GetUI();
    Graph* pGr = pControl->getGraph();

    pUI->PrintMessage("Click points to form the irregular polygon. Right click when done.");

    Point points[20]; // allow max 20 vertices
    int count = 0;
    int x, y;

    while (true)
    {
        pUI->GetPointClicked(x, y);
        if (pUI->IsRightClick(x, y)) break; // You can implement a helper for right click detection

        if (count < 20)
        {
            points[count].x = x;
            points[count].y = y;
            count++;
            pUI->PrintMessage("Point added. Click again or right click to finish.");
        }
        else
        {
            pUI->PrintMessage("Maximum points reached.");
            break;
        }
    }

    GfxInfo gfx = pUI->getGfxInfo();
    shape* p = new IrregularPolygon(points, count, gfx);
    pGr->Addshape(p);
}
