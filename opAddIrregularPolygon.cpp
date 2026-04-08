#include "opAddIrregularPolygon.h"
#include "..\controller.h"
#include "..\GUI\GUI.h"
#include "..\Shapes\IrregularPolygon.h"

#define MAX_PTS 20

opAddIrregularPolygon::opAddIrregularPolygon(controller* pCont) : operation(pCont) {}

void opAddIrregularPolygon::Execute()
{
    GUI* pUI = pControl->GetUI();
    Graph* pGr = pControl->getGraph();

    Point points[MAX_PTS];
    int count = 0;
    Point P;

    pUI->PrintMessage("Click to add points. Right-click to finish.");

    while (count < MAX_PTS)
    {
        pUI->GetPointClicked(P.x, P.y);

        // Check if right-click (terminate signal)
        if (P.x == -1 && P.y == -1)
            break;

        points[count++] = P;

        if (count > 1)
            pUI->DrawLINE(points[count - 2], points[count - 1], pUI->getCurrentGfxInfo());
    }

    if (count < 3)
    {
        pUI->PrintMessage("Polygon must have at least 3 points.");
        return;
    }

    GfxInfo gfx = pUI->getCurrentGfxInfo();
    int pinWidth = pUI->getCrntPenWidth();

    shape* poly = new IrregularPolygon(points, count, gfx, pinWidth);
    pGr->Addshape(poly);
    pUI->PrintMessage("Irregular Polygon Added.");
}
