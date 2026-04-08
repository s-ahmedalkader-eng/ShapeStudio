#include "GUI.h"
#include "math.h"
#define pi 3.141592653589793238462643383279502884197

GUI::GUI()
{
    width = 1300;
    height = 700;
    wx = 5;
    wy = 5;

    StatusBarHeight = 50;
    ToolBarHeight = 50;
    MenuIconWidth = 80;
    DrawColor = BLACK;
    FillColor = YELLOW;
    MsgColor = WHITE;
    BkGrndColor = WHITE;
    HighlightColor = MAGENTA;
    StatusBarColor = PURPLE;
    PenWidth = 3;

    pWind = CreateWind(width, height, wx, wy);
    pWind->ChangeTitle("- - - - - - - - - - PAINT ^ ^ PLAY - - - - - - - - - -");

    CreateDrawToolBar();
    CreateDrawToolBar2();
    CreateStatusBar();
}

void GUI::GetPointClicked(int& x, int& y) const
{
    pWind->WaitMouseClick(x, y);
}

string GUI::GetSrting() const
{
    string Label;
    char Key;
    keytype ktype;
    pWind->FlushKeyQueue();
    while (1)
    {
        ktype = pWind->WaitKeyPress(Key);
        if (ktype == ESCAPE)
            return "";
        if (Key == 13)
            return Label;
        if (Key == 8 && Label.size() > 0)
            Label.resize(Label.size() - 1);
        else if (Key != 8)
            Label += Key;
        PrintMessage(Label);
    }
}

color GUI::parseColor(const string& colorStr) {
    int r, g, b;
    sscanf_s(colorStr.c_str(), "RGB(%d %d %d)", &r, &g, &b);
    return color(r, g, b);
}

operationType GUI::GetUseroperation() const
{
    int x, y;
    pWind->WaitMouseClick(x, y);

    if (y >= 0 && y < ToolBarHeight)
    {
        int ClickedIconOrder = (x / MenuIconWidth);
        switch (ClickedIconOrder)
        {
        case ICON_RECT: return DRAW_RECT;
        case ICON_TRI: return DRAW_TRI;
        case ICON_LINE: return DRAW_LINE;
        case ICON_CIRC: return DRAW_CIRC;
        case ICON_SQ: return DRAW_SQ;
        case ICON_OVAL: return Draw_OVAL;
        case ICON_HEX: return DRAW_HEX;
        case ICON_COLOR: return CHNG_DRAW_CLR;
        case ICON_DEL: return DEL;
        case ICON_paint: return CHNG_FILL_CLR;
        case ICON_SEL: return SELECT;
        case ICON_ROT: return ROTATE;
        case ICON_RESIZE: return RESIZE;
        case ICON_COPY: return COPY;
        case ICON_PASTE: return PASTE;
        case ICON_EXIT: return EXIT;
        default: return EMPTY;
        }
    }
    if (x >= 0 && x < 50)
    {
        int ClickedIconOrder2 = ((y / 40) - 1);
        switch (ClickedIconOrder2)
        {
        case ICON_RECT: return DRAW_RECT;
        case ICON_TRI: return DRAW_TRI;
        case ICON_LINE: return DRAW_LINE;
        case ICON_CIRC: return DRAW_CIRC;
        case ICON_SQ: return DRAW_SQ;
        case ICON_OVAL: return Draw_OVAL;
        case ICON_HEX: return DRAW_HEX;
        case ICON_COLOR: return CHNG_DRAW_CLR;
        case ICON_DEL: return DEL;
        case ICON_paint: return CHNG_FILL_CLR;
        case ICON_SEL: return SELECT;
        case ICON_ROT: return ROTATE;
        case ICON_RESIZE: return RESIZE;
        case ICON_COPY: return COPY;
        case ICON_PASTE: return PASTE;
        case ICON_EXIT: return EXIT;
        case ICON_IRREGULAR_POLY: return DRAW_IRREGULAR_POLY;  // ✅ Added here
        default: return EMPTY;
        }
    }

    if (y >= ToolBarHeight && y < height - StatusBarHeight)
        return DRAWING_AREA;

    return STATUS;
}

window* GUI::CreateWind(int w, int h, int x, int y) const
{
    window* pW = new window(w, h, x, y);
    pW->SetBrush(BkGrndColor);
    pW->SetPen(BkGrndColor, 1);
    pW->DrawRectangle(0, ToolBarHeight, w, h);
    return pW;
}

void GUI::CreateStatusBar() const
{
    pWind->SetPen(StatusBarColor, 1);
    pWind->SetBrush(StatusBarColor);
    pWind->DrawRectangle(0, height - StatusBarHeight, width, height);
}

void GUI::SetCrntDrawColor(color x) { DrawColor = x; }
void GUI::SetCrntFillColor(color x) { FillColor = x; }

void GUI::ClearStatusBar() const
{
    pWind->SetPen(StatusBarColor, 1);
    pWind->SetBrush(StatusBarColor);
    pWind->DrawRectangle(0, height - StatusBarHeight, width, height);
}

void GUI::CreateDrawToolBar()
{
    string MenuIconImages[DRAW_ICON_COUNT];
    MenuIconImages[ICON_CIRC] = "images\\MenuIcons\\Menu_Circ.jpg";
    MenuIconImages[ICON_LINE] = "images\\MenuIcons\\Menu_Line.jpg";
    MenuIconImages[ICON_RECT] = "images\\MenuIcons\\Menu_Rect.jpg";
    MenuIconImages[ICON_TRI] = "images\\MenuIcons\\Menu_Tri.jpg";
    MenuIconImages[ICON_SQ] = "images\\MenuIcons\\Menu_squ.jpg";
    MenuIconImages[ICON_OVAL] = "images\\MenuIcons\\Menu_oval.jpg";
    MenuIconImages[ICON_HEX] = "images\\MenuIcons\\Menu_hexagon.jpg";
    MenuIconImages[ICON_COLOR] = "images\\MenuIcons\\Menu_colorpalette.jpg";
    MenuIconImages[ICON_DEL] = "images\\MenuIcons\\Menu_delete.jpg";
    MenuIconImages[ICON_paint] = "images\\MenuIcons\\Menu_paintbucket.jpg";
    MenuIconImages[ICON_SEL] = "images\\MenuIcons\\Menu_select.jpg";
    MenuIconImages[ICON_ROT] = "images\\MenuIcons\\Rotate_Icon.jpg";
    MenuIconImages[ICON_RESIZE] = "images\\MenuIcons\\Resize.jpg";
    MenuIconImages[ICON_COPY] = "images\\MenuIcons\\Copy.jpg";
    MenuIconImages[ICON_PASTE] = "images\\MenuIcons\\Paste.jpg";
    MenuIconImages[ICON_EXIT] = "images\\MenuIcons\\Menu_Exit.jpg";

    for (int i = 0; i < DRAW_ICON_COUNT; i++)
        pWind->DrawImage(MenuIconImages[i], i * MenuIconWidth, 0, MenuIconWidth, ToolBarHeight);
}

void GUI::CreateDrawToolBar2()
{
    int iconWidth = ToolBarHeight;
    int iconHeight = 40;

    string MenuIconImages[DRAW_ICON_COUNT2];
    MenuIconImages[ICON_SENTBACK] = "images\\MenuIcons\\Sendtoback.jpg";
    MenuIconImages[ICON_STICK] = "images\\MenuIcons\\stickimage.jpg";
    MenuIconImages[ICON_SAVE] = "images\\MenuIcons\\Save.jpg";
    MenuIconImages[ICON_LOAD] = "images\\MenuIcons\\load.jpg";
    MenuIconImages[ICON_IRREGULAR_POLY] = "images\\MenuIcons\\Menu_irregular_poly.jpg"; // ✅ Fix

    for (int i = 0; i < DRAW_ICON_COUNT2; i++) {
        pWind->DrawImage(MenuIconImages[i], 0, ((i + 1) * iconHeight), iconWidth, iconHeight);
    }
}

void GUI::ClearDrawArea() const
{
    pWind->SetPen(BkGrndColor, 1);
    pWind->SetBrush(BkGrndColor);
    pWind->DrawRectangle(50, ToolBarHeight, width, height - StatusBarHeight);
}

void GUI::setFill(bool state) { fillingState = state; }
bool GUI::getFill() const { return fillingState; }

void GUI::PrintMessage(string msg) const
{
    ClearStatusBar();
    pWind->SetPen(MsgColor, 50);
    pWind->SetFont(24, BOLD, BY_NAME, "Arial");
    pWind->DrawString(10, height - (int)(0.75 * StatusBarHeight), msg);
}

color GUI::GetPalet() const
{
    window* win = CreateWind(300, 300, 0, 0);
    string img = "images\\MenuIcons\\colorPalette.jpg";
    string img2 = "images\\MenuIcons\\NoFill.jpg";
    win->DrawImage(img, 0, 0, 300, 250);
    win->DrawImage(img2, 0, 250, 300, 50);
    int x, y;
    win->WaitMouseClick(x, y);
    color clr = win->GetColor(x, y);
    delete win;
    return clr;
}

void GUI::SetCurrentDrawColor(color newColor) { DrawColor = newColor; }
void GUI::SetCurrentFillColor(color newColorf) { FillColor = newColorf; }
void GUI::ShowColorPalette() const { GetPalet(); }

color GUI::getCrntDrawColor() const { return DrawColor; }
color GUI::getCrntFillColor() const { return FillColor; }
int GUI::getCrntPenWidth() const { return PenWidth; }

void GUI::DrawPolygon(Point* vertices, int VerticesCount, GfxInfo PolygonGfxInfo, int pw) const
{
    color DrawingClr = PolygonGfxInfo.isSelected ? HighlightColor : PolygonGfxInfo.DrawClr;
    pWind->SetPen(DrawingClr, pw);

    drawstyle style = PolygonGfxInfo.isFilled ? FILLED : FRAME;
    if (style == FILLED)
        pWind->SetBrush(PolygonGfxInfo.FillClr);

    int* x = new int[VerticesCount];
    int* y = new int[VerticesCount];
    for (int i = 0; i < VerticesCount; ++i) {
        x[i] = vertices[i].x;
        y[i] = vertices[i].y;
    }

    pWind->DrawPolygon(x, y, VerticesCount, style);
    delete[] x;
    delete[] y;
}

GUI::~GUI()
{
    delete pWind;
}
