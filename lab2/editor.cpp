#include "editor.h"
#include "resource.h"

ShapeEditor::ShapeEditor() {
    count = 0;
    currentType = SHAPE_POINT;
    isDrawing = false;
    for (int i = 0; i < N; i++) {
        pcshape[i] = nullptr;
    }
}

ShapeEditor::~ShapeEditor() {
    for (int i = 0; i < count; i++) {
        delete pcshape[i];
    }
}

void ShapeEditor::Start(int type) {
    currentType = type;
}

void ShapeEditor::DrawRubberBand(HWND hWnd) {
    HDC hdc = GetDC(hWnd);
    SetROP2(hdc, R2_NOTXORPEN);

    HPEN hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
    HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
    HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));

    switch (currentType) {
    case SHAPE_LINE:
        MoveToEx(hdc, x1, y1, NULL);
        LineTo(hdc, x2, y2);
        break;
    case SHAPE_RECT:
        Rectangle(hdc, x1, y1, x2, y2);
        break;
    case SHAPE_ELLIPSE:
        Ellipse(hdc, 2 * x1 - x2, 2 * y1 - y2, x2, y2);
        break;
    }

    SelectObject(hdc, hOldBrush);
    SelectObject(hdc, hOldPen);
    DeleteObject(hPen);
    ReleaseDC(hWnd, hdc);
}

void ShapeEditor::OnLBdown(HWND hWnd) {
    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);

    x1 = x2 = pt.x;
    y1 = y2 = pt.y;
    isDrawing = true;
}

void ShapeEditor::OnMouseMove(HWND hWnd) {
    if (!isDrawing) return;

    DrawRubberBand(hWnd);

    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);
    x2 = pt.x;
    y2 = pt.y;

    DrawRubberBand(hWnd);
}

void ShapeEditor::OnLBup(HWND hWnd) {
    if (!isDrawing) return;
    isDrawing = false;

    DrawRubberBand(hWnd);

    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);
    x2 = pt.x;
    y2 = pt.y;

    if (count < N) {
        Shape* newShape = nullptr;
        switch (currentType) {
        case SHAPE_POINT:   newShape = new PointShape(); break;
        case SHAPE_LINE:    newShape = new LineShape(); break;
        case SHAPE_RECT:    newShape = new RectShape(); break;
        case SHAPE_ELLIPSE: newShape = new EllipseShape(); break;
        }

        if (newShape != nullptr) {
            newShape->Set(x1, y1, x2, y2);
            pcshape[count++] = newShape;
            InvalidateRect(hWnd, NULL, TRUE);
        }
    }
}

void ShapeEditor::OnPaint(HWND hWnd) {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hWnd, &ps);

    for (int i = 0; i < count; i++) {
        if (pcshape[i] != nullptr) {
            pcshape[i]->Show(hdc);
        }
    }

    EndPaint(hWnd, &ps);
}

void ShapeEditor::OnInitMenuPopup(HWND hWnd, WPARAM wParam) {
    HMENU hMenu = (HMENU)wParam;
    CheckMenuItem(hMenu, IDM_POINT,   MF_BYCOMMAND | (currentType == SHAPE_POINT ? MF_CHECKED : MF_UNCHECKED));
    CheckMenuItem(hMenu, IDM_LINE,    MF_BYCOMMAND | (currentType == SHAPE_LINE ? MF_CHECKED : MF_UNCHECKED));
    CheckMenuItem(hMenu, IDM_RECT,    MF_BYCOMMAND | (currentType == SHAPE_RECT ? MF_CHECKED : MF_UNCHECKED));
    CheckMenuItem(hMenu, IDM_ELLIPSE, MF_BYCOMMAND | (currentType == SHAPE_ELLIPSE ? MF_CHECKED : MF_UNCHECKED));
}