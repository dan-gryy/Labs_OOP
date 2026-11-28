#include "my_editor.h"
#include "resource.h"
#include <cstdio>

MyEditor* MyEditor::pInstance = nullptr;

MyEditor* MyEditor::getInstance() {
    if (pInstance == nullptr) {
        pInstance = new MyEditor();
    }
    return pInstance;
}

void MyEditor::destroyInstance() {
    delete pInstance;
    pInstance = nullptr;
}

MyEditor::MyEditor() {
    count = 0;
    selectedIndex = -1;
    currentPrototype = new PointShape();
    currentId = IDM_POINT;
    isDrawing = false;
    hWndMain = nullptr;
    hWndToolbar = nullptr;
    pcshape = new Shape*[N];
    for (int i = 0; i < N; i++) {
        pcshape[i] = nullptr;
    }
}

MyEditor::~MyEditor() {
    table.Close();
    for (int i = 0; i < count; i++) {
        delete pcshape[i];
    }
    delete[] pcshape;
    delete currentPrototype;
}

HBITMAP MyEditor::CreateIconsBitmap(HDC hdc) {
    HDC hMemDC = CreateCompatibleDC(hdc);
    HBITMAP hBmp = CreateCompatibleBitmap(hdc, 96, 16);
    HBITMAP hOldBmp = (HBITMAP)SelectObject(hMemDC, hBmp);

    HBRUSH hBgBrush = CreateSolidBrush(GetSysColor(COLOR_BTNFACE));
    RECT rcAll = { 0, 0, 96, 16 };
    FillRect(hMemDC, &rcAll, hBgBrush);
    DeleteObject(hBgBrush);

    HPEN hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
    HPEN hOldPen = (HPEN)SelectObject(hMemDC, hPen);
    HBRUSH hOldBrush = (HBRUSH)SelectObject(hMemDC, GetStockObject(NULL_BRUSH));

    Ellipse(hMemDC, 6, 6, 10, 10);

    MoveToEx(hMemDC, 18, 13, NULL);
    LineTo(hMemDC, 29, 2);

    Rectangle(hMemDC, 34, 3, 46, 13);

    HBRUSH hBlueBrush = CreateSolidBrush(RGB(135, 206, 250));
    SelectObject(hMemDC, hBlueBrush);
    Ellipse(hMemDC, 50, 3, 62, 13);
    SelectObject(hMemDC, GetStockObject(NULL_BRUSH));
    DeleteObject(hBlueBrush);

    MoveToEx(hMemDC, 67, 12, NULL);
    LineTo(hMemDC, 77, 4);
    Ellipse(hMemDC, 65, 10, 69, 14);
    Ellipse(hMemDC, 75, 2, 79, 6);

    Rectangle(hMemDC, 82, 5, 91, 14);
    Rectangle(hMemDC, 85, 2, 94, 11);
    MoveToEx(hMemDC, 82, 5, NULL); LineTo(hMemDC, 85, 2);
    MoveToEx(hMemDC, 91, 5, NULL); LineTo(hMemDC, 94, 2);
    MoveToEx(hMemDC, 82, 14, NULL); LineTo(hMemDC, 85, 11);
    MoveToEx(hMemDC, 91, 14, NULL); LineTo(hMemDC, 94, 11);

    SelectObject(hMemDC, hOldBrush);
    SelectObject(hMemDC, hOldPen);
    DeleteObject(hPen);
    SelectObject(hMemDC, hOldBmp);
    DeleteDC(hMemDC);

    return hBmp;
}

void MyEditor::OnCreate(HWND hWnd) {
    hWndMain = hWnd;

    INITCOMMONCONTROLSEX icex;
    icex.dwSize = sizeof(INITCOMMONCONTROLSEX);
    icex.dwICC = ICC_BAR_CLASSES | ICC_LISTVIEW_CLASSES;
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
    SendMessageW(hWndToolbar, TB_ADDBITMAP, 6, (LPARAM)&tbab);

    TBBUTTON tbb[6] = {
        { 0, IDM_POINT,   TBSTATE_ENABLED | TBSTATE_CHECKED, BTNS_CHECKGROUP, {0}, 0, 0 },
        { 1, IDM_LINE,    TBSTATE_ENABLED,                   BTNS_CHECKGROUP, {0}, 0, 0 },
        { 2, IDM_RECT,    TBSTATE_ENABLED,                   BTNS_CHECKGROUP, {0}, 0, 0 },
        { 3, IDM_ELLIPSE, TBSTATE_ENABLED,                   BTNS_CHECKGROUP, {0}, 0, 0 },
        { 4, IDM_LINEOO,  TBSTATE_ENABLED,                   BTNS_CHECKGROUP, {0}, 0, 0 },
        { 5, IDM_CUBE,    TBSTATE_ENABLED,                   BTNS_CHECKGROUP, {0}, 0, 0 }
    };

    SendMessageW(hWndToolbar, TB_ADDBUTTONSW, 6, (LPARAM)&tbb);
    SendMessageW(hWndToolbar, TB_AUTOSIZE, 0, 0);

    table.Create(hWnd);
    table.SetOnSelect([this](int idx) {
        selectedIndex = idx;
        InvalidateRect(hWndMain, NULL, TRUE);
    });
    table.SetOnDelete([this](int idx) {
        if (idx >= 0 && idx < count) {
            delete pcshape[idx];
            for (int i = idx; i < count - 1; i++) {
                pcshape[i] = pcshape[i + 1];
            }
            pcshape[--count] = nullptr;
            selectedIndex = -1;
            table.RemoveRow(idx);
            SaveToCSV();
            InvalidateRect(hWndMain, NULL, TRUE);
        }
    });

    UpdateTitleAndToolbar(hWnd);
}

void MyEditor::OnSize(HWND hWnd) {
    if (hWndToolbar) {
        SendMessageW(hWndToolbar, TB_AUTOSIZE, 0, 0);
    }
}

void MyEditor::OnNotify(HWND hWnd, WPARAM wParam, LPARAM lParam) {
    LPNMHDR pnmh = (LPNMHDR)lParam;
    if (pnmh->code == TTN_GETDISPINFOW) {
        LPNMTTDISPINFOW lpttd = (LPNMTTDISPINFOW)lParam;
        switch (lpttd->hdr.idFrom) {
        case IDM_POINT:   lstrcpyW(lpttd->szText, L"Крапка"); break;
        case IDM_LINE:    lstrcpyW(lpttd->szText, L"Лінія"); break;
        case IDM_RECT:    lstrcpyW(lpttd->szText, L"Прямокутник"); break;
        case IDM_ELLIPSE: lstrcpyW(lpttd->szText, L"Еліпс"); break;
        case IDM_LINEOO:  lstrcpyW(lpttd->szText, L"Лінія з кружечками"); break;
        case IDM_CUBE:    lstrcpyW(lpttd->szText, L"Каркас куба"); break;
        }
    }
}

void MyEditor::UpdateTitleAndToolbar(HWND hWnd) {
    const wchar_t* title = L"OOP_lab5";
    switch (currentId) {
    case IDM_POINT:   title = L"OOP_lab5 - Крапка"; break;
    case IDM_LINE:    title = L"OOP_lab5 - Лінія"; break;
    case IDM_RECT:    title = L"OOP_lab5 - Прямокутник"; break;
    case IDM_ELLIPSE: title = L"OOP_lab5 - Еліпс"; break;
    case IDM_LINEOO:  title = L"OOP_lab5 - Лінія з кружечками"; break;
    case IDM_CUBE:    title = L"OOP_lab5 - Каркас куба"; break;
    }

    SetWindowTextW(hWnd, title);

    if (hWndToolbar) {
        SendMessageW(hWndToolbar, TB_CHECKBUTTON, currentId, MAKELPARAM(TRUE, 0));
    }
}

void MyEditor::Start(HWND hWnd, Shape* prototype, int id) {
    delete currentPrototype;
    currentPrototype = prototype;
    currentId = id;
    UpdateTitleAndToolbar(hWnd);
}

void MyEditor::ToggleTable() {
    table.Toggle();
}

void MyEditor::SaveToCSV() {
    FILE* f = _wfopen(L"objects.csv", L"w, ccs=UTF-8");
    if (!f) return;

    fwprintf(f, L"Назва;x1;y1;x2;y2\n");
    for (int i = 0; i < count; i++) {
        if (pcshape[i]) {
            fwprintf(f, L"%ls;%ld;%ld;%ld;%ld\n",
                pcshape[i]->GetName(),
                pcshape[i]->GetX1(),
                pcshape[i]->GetY1(),
                pcshape[i]->GetX2(),
                pcshape[i]->GetY2());
        }
    }
    fclose(f);
}

void MyEditor::DrawRubberBand(HWND hWnd) {
    HDC hdc = GetDC(hWnd);
    SetROP2(hdc, R2_NOTXORPEN);

    HPEN hPen = CreatePen(PS_DOT, 1, RGB(255, 0, 0));
    HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
    HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));

    switch (currentId) {
    case IDM_LINE:
    case IDM_LINEOO:
        MoveToEx(hdc, x1, y1, NULL);
        LineTo(hdc, x2, y2);
        break;
    case IDM_RECT:
    case IDM_CUBE:
        Rectangle(hdc, 2 * x1 - x2, 2 * y1 - y2, x2, y2);
        break;
    case IDM_ELLIPSE:
        Ellipse(hdc, x1, y1, x2, y2);
        break;
    }

    SelectObject(hdc, hOldBrush);
    SelectObject(hdc, hOldPen);
    DeleteObject(hPen);
    ReleaseDC(hWnd, hdc);
}

void MyEditor::OnLBdown(HWND hWnd) {
    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);

    x1 = x2 = pt.x;
    y1 = y2 = pt.y;
    isDrawing = true;
}

void MyEditor::OnMouseMove(HWND hWnd) {
    if (!isDrawing) return;

    DrawRubberBand(hWnd);

    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);
    x2 = pt.x;
    y2 = pt.y;

    DrawRubberBand(hWnd);
}

void MyEditor::OnLBup(HWND hWnd) {
    if (!isDrawing) return;
    isDrawing = false;

    DrawRubberBand(hWnd);

    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);
    x2 = pt.x;
    y2 = pt.y;

    if (count < N && currentPrototype != nullptr) {
        Shape* newShape = currentPrototype->Clone();
        newShape->Set(x1, y1, x2, y2);
        pcshape[count++] = newShape;
        table.AddRow(newShape->GetName(), x1, y1, x2, y2);
        SaveToCSV();
        InvalidateRect(hWnd, NULL, TRUE);
    }
}

void MyEditor::OnPaint(HWND hWnd) {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hWnd, &ps);

    for (int i = 0; i < count; i++) {
        if (pcshape[i] != nullptr) {
            pcshape[i]->Show(hdc, i == selectedIndex);
        }
    }

    EndPaint(hWnd, &ps);
}