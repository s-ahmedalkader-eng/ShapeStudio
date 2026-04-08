#include "opLoad.h"
#include "..\controller.h"
#include "..\GUI\GUI.h"
#include "..\Shapes\Graph.h"
#include <fstream>

opLoad::opLoad(controller* pCont) : operation(pCont)
{
}

void opLoad::Execute()
{
    GUI* pUI = pControl->GetUI();
    Graph* pGr = pControl->getGraph();

    pUI->PrintMessage("Enter filename to load (without extension): ");
    string fileName = pUI->GetSrting();
    fileName += ".txt";

    ifstream input(fileName);
    if (!input.is_open())
    {
        pUI->PrintMessage("Error: File not found.");
        return;
    }

    // Clear old shapes before loading
    for (int i = 0; i < pGr->GetShapeCount(); i++)
    {
        delete pGr->GetShapesList()[i];
        pGr->GetShapesList()[i] = nullptr;
    }
    pGr->UpdateShapeCount(0);

    // Let Graph handle loading using shape::Load()
    pGr->load(input);

    input.close();
    pUI->PrintMessage("Graph loaded successfully from " + fileName);
}
