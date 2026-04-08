#include "Graph.h"
#include "../GUI/GUI.h"
#include "../Shapes/Rect.h"
#include "../Shapes/Triangle.h"
#include "../Shapes/Circle.h"
#include "../Shapes/Square.h"
#include "../Shapes/Line.h"
#include "../Shapes/Oval.h"
#include "../Shapes/RegPolygon.h"

Graph::Graph()
{
    shapeCount = 0;
    selectedShape = nullptr;
    CopyCount = 0;
}

Graph::~Graph()
{
    for (int i = 0; i < shapeCount; i++)
        delete shapesList[i];
}

int Graph::getShapeCount() {
    return shapeCount;
}

void Graph::Addshape(shape* pShp)
{
    if (shapeCount < maxShapeCount)
        shapesList[shapeCount++] = pShp;
}

void Graph::Draw(GUI* pUI) const
{
    pUI->ClearDrawArea();
    for (int i = 0; i < shapeCount; i++)
    {
        if (shapesList[i])
            shapesList[i]->Draw(pUI);
    }
}

void Graph::Save(ofstream& outfile)
{
    outfile << shapeCount << endl;
    for (int i = 0; i < shapeCount; ++i)
    {
        if (shapesList[i])
            shapesList[i]->Save(outfile);
    }
}

void Graph::load(ifstream& inputfile)
{
    // Reset current shapes
    for (int i = 0; i < shapeCount; ++i)
    {
        delete shapesList[i];
        shapesList[i] = nullptr;
    }
    shapeCount = 0;

    int count;
    inputfile >> count;

    for (int i = 0; i < count; ++i)
    {
        string shapeType;
        inputfile >> shapeType;

        shape* newShape = nullptr;

        if (shapeType == "RECT") newShape = new Rect;
        else if (shapeType == "TRI") newShape = new Triangle;
        else if (shapeType == "CIRC") newShape = new Circle;
        else if (shapeType == "SQR") newShape = new Square;
        else if (shapeType == "LINE") newShape = new Line;
        else if (shapeType == "OVAL") newShape = new Oval;
        else if (shapeType == "REGPOLY") newShape = new RegPolygon;

        if (newShape)
        {
            newShape->Load(inputfile);
            Addshape(newShape);
        }
    }
}

bool Graph::SelectShapeAt(int x, int y)
{
    for (int i = 0; i < shapeCount; ++i)
    {
        if (shapesList[i]->IsPointInside(x, y))
        {
            shapesList[i]->SetSelected(true);
            return true;
        }
    }
    return false;
}

shape* Graph::Getshape(int x, int y) const
{
    for (int i = 0; i < shapeCount; ++i)
    {
        if (shapesList[i] && shapesList[i]->IsPointInside(x, y))
            return shapesList[i];
    }
    return nullptr;
}

shape** Graph::GetShapesList()
{
    return shapesList;
}

int Graph::GetShapeCount() const
{
    return shapeCount;
}

int Graph::UpdateShapeCount(int x)
{
    shapeCount = x;
    return shapeCount;
}

void Graph::SetCopyCount(shape* shape)
{
    for (int i = 0; i < shapeCount; i++)
    {
        if (shapesList[i] == shape)
            CopyCount++;
    }
}

int Graph::GetCopyCount()
{
    return CopyCount;
}

shape** Graph::GetCopiedShapesList()
{
    return CopiedShapesList;
}
