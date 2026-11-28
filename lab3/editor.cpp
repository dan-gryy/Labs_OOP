#include "editor.h"
#include "resource.h"

ShapeEditor::ShapeEditor() {
    count = 0;
    currentType = SHAPE_POINT;
    isDrawing = false;
    hWndToolbar = nullptr;
    pcshape = new Shape*[N];
    for (int i = 0; i < N; i++) {
        pcshape[i] = nullptr;
    }
}

ShapeEditor::~ShapeEditor() {
    for (int i = 0; i < count; i++) {
        delete pcshape[i];
    }
    delete[] pcshape;
}

HBITMAP ShapeEditor::CreateIconsBitmap(HDC hdc) {
    HDC hMemDC = CreateCompatibleDC(hdc);
    HBITMAP hBmp = CreateCompatibleBitmap(hdc, 64, 16);
    HBITMAP hOldBmp = (HBITMAP)SelectObject(hMemDC, hBmp);

    HBRUSH hBgBrush = CreateSolidBrush(GetSysColor(COLOR_BTNFACE));
    RECT rcAll = { 0, 0, 64, 16 };
    FillRect(hMemDC, &rcAll, hBgBrush);
    DeleteObject(hBgBrush);

    HPEN hPen = CreatePen(PS_SOLID, 2, RGB(0, 0, 0));
    HPEN hOldPen = (HPEN)SelectObject(hMemDC, hPen);
    HBRUSH hOldBrush = (HBRUSH)SelectObject(hMemDC, GetStockObject(NULL_BRUSH));

    Ellipse(hMemDC, 6, 6, 10, 10);

    MoveToEx(hMemDC, 18, 13, NULL);
    LineTo(hMemDC, 29, 2);

    Rectangle(hMemDC, 34, 3, 46, 13);

    HBRUSH hBlueBrush = CreateSolidBrush(RGB(135, 206, 250));
    SelectObject(hMemDC, hBlueBrush);
    Ellipse(hMemDC, 50, 3, 62, 13);
    DeleteObject(hBlueBrush);

    SelectObject(hMemDC, hOldBrush);
    SelectObject(hMemDC, hOldPen);
    DeleteObject(hPen);
    SelectObject(hMemDC, hOldBmp);
    DeleteDC(hMemDC);

    return hBmp;
}

void ShapeEditor::OnCreate(HWND hWnd) {
    INITCOMMONCONTROLSEX icex;
    icex.dwSize = sizeof(INITCOMMONCONTROLSEX);
    icex.dwICC = ICC_BAR_CLASSES;
    InitCommonControlsEx(&icex);

    hWndToolbar = CreateWindowExW(
        0, TOOLBARCLASSNAMEW, NULL,
        WS_CHILD | WS_VISIBLE | TBSTYLE_TOOLTIPS | CCS_TOP,
        0, 0, 0, 0,
        hWnd, (HMENU)1, GetModuleHandle(NULL), NULL
    );

    SendMessageW(hWndToolbar, TB_BUTTONSTRUCTSIZE, (WPARAM)sizeof(TBBUTTON), 0);

    HDC hdc = GetDC(hWnd);
    HBITMAP hBmp = CreateIconsBitmap(hdc);
    ReleaseDC(hWnd, hdc);

    TBADDBITMAP tbab;
    tbab.hInst = NULL;
    tbab.nID = (UINT_PTR)hBmp;
    SendMessageW(hWndToolbar, TB_ADDBITMAP, 4, (LPARAM)&tbab);

    TBBUTTON tbb[4] = {
        { 0, IDM_POINT,   TBSTATE_ENABLED | TBSTATE_CHECKED, BTNS_CHECKGROUP, {0}, 0, 0 },
        { 1, IDM_LINE,    TBSTATE_ENABLED,                   BTNS_CHECKGROUP, {0}, 0, 0 },
        { 2, IDM_RECT,    TBSTATE_ENABLED,                   BTNS_CHECKGROUP, {0}, 0, 0 },
        { 3, IDM_ELLIPSE, TBSTATE_ENABLED,                   BTNS_CHECKGROUP, {0}, 0, 0 }
    };

    SendMessageW(hWndToolbar, TB_ADDBUTTONSW, 4, (LPARAM)&tbb);
    SendMessageW(hWndToolbar, TB_AUTOSIZE, 0, 0);

    UpdateTitleAndToolbar(hWnd);
}

void ShapeEditor::OnSize(HWND hWnd) {
    if (hWndToolbar) {
        SendMessageW(hWndToolbar, TB_AUTOSIZE, 0, 0);
    }
}

void ShapeEditor::OnNotify(HWND hWnd, WPARAM wParam, LPARAM lParam) {
    LPNMHDR pnmh = (LPNMHDR)lParam;
    if (pnmh->code == TTN_GETDISPINFOW) {
        LPNMTTDISPINFOW lpttd = (LPNMTTDISPINFOW)lParam;
        switch (lpttd->hdr.idFrom) {
        case IDM_POINT:   lstrcpyW(lpttd->szText, L"Крапка"); break;
        case IDM_LINE:    lstrcpyW(lpttd->szText, L"Лінія"); break;
        case IDM_RECT:    lstrcpyW(lpttd->szText, L"Прямокутник"); break;
        case IDM_ELLIPSE: lstrcpyW(lpttd->szText, L"Еліпс"); break;
        }
    }
}

void ShapeEditor::UpdateTitleAndToolbar(HWND hWnd) {
    const wchar_t* title = L"OOP_lab3";
    int activeId = IDM_POINT;

    switch (currentType) {
    case SHAPE_POINT:
        title = L"OOP_lab3 - Крапка";
        activeId = IDM_POINT;
        break;
    case SHAPE_LINE:
        title = L"OOP_lab3 - Лінія";
        activeId = IDM_LINE;
        break;
    case SHAPE_RECT:
        title = L"OOP_lab3 - Прямокутник";
        activeId = IDM_RECT;
        break;
    case SHAPE_ELLIPSE:
        title = L"OOP_lab3 - Еліпс";
        activeId = IDM_ELLIPSE;
        break;
    }

    SetWindowTextW(hWnd, title);

    if (hWndToolbar) {
        SendMessageW(hWndToolbar, TB_CHECKBUTTON, activeId, MAKELPARAM(TRUE, 0));
    }
}

void ShapeEditor::Start(HWND hWnd, int type) {
    currentType = type;
    UpdateTitleAndToolbar(hWnd);
}

void ShapeEditor::DrawRubberBand(HWND hWnd) {
    HDC hdc = GetDC(hWnd);
    SetROP2(hdc, R2_NOTXORPEN);

    HPEN hPen = CreatePen(PS_SOLID, 1, RGB(255, 0, 0));
    HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
    HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));

    switch (currentType) {
    case SHAPE_LINE:
        MoveToEx(hdc, x1, y1, NULL);
        LineTo(hdc, x2, y2);
        break;
    case SHAPE_RECT:
        Rectangle(hdc, 2 * x1 - x2, 2 * y1 - y2, x2, y2);
        break;
    case SHAPE_ELLIPSE:
        Ellipse(hdc, x1, y1, x2, y2);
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