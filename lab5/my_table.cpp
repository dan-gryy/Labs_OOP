#include "my_table.h"
#include <cstdio>

MyTable::MyTable() {
    hWndTable = nullptr;
    hWndListView = nullptr;
    hWndParent = nullptr;
}

MyTable::~MyTable() {
    Close();
}

void MyTable::Create(HWND parent) {
    hWndParent = parent;

    WNDCLASSEXW wcex = { 0 };
    wcex.cbSize = sizeof(WNDCLASSEXW);
    wcex.lpfnWndProc = TableWndProc;
    wcex.hInstance = GetModuleHandle(NULL);
    wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszClassName = L"MyTableWindowClass";
    RegisterClassExW(&wcex);

    hWndTable = CreateWindowExW(
        WS_EX_TOOLWINDOW,
        L"MyTableWindowClass",
        L"Таблиця об'єктів",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_THICKFRAME,
        820, 100, 420, 400,
        parent, nullptr, GetModuleHandle(NULL), this
    );

    hWndListView = CreateWindowExW(
        0, WC_LISTVIEWW, L"",
        WS_CHILD | WS_VISIBLE | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
        0, 0, 400, 360,
        hWndTable, (HMENU)1001, GetModuleHandle(NULL), nullptr
    );

    ListView_SetExtendedListViewStyle(hWndListView, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);

    LVCOLUMNW lvc = { 0 };
    lvc.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_SUBITEM;

    const wchar_t* headers[] = { L"Назва", L"x1", L"y1", L"x2", L"y2" };
    int widths[] = { 160, 55, 55, 55, 55 };

    for (int i = 0; i < 5; i++) {
        lvc.iSubItem = i;
        lvc.pszText = (LPWSTR)headers[i];
        lvc.cx = widths[i];
        SendMessageW(hWndListView, LVM_INSERTCOLUMNW, i, (LPARAM)&lvc);
    }
}

void MyTable::Toggle() {
    if (!hWndTable) return;
    if (IsWindowVisible(hWndTable)) {
        ShowWindow(hWndTable, SW_HIDE);
    } else {
        ShowWindow(hWndTable, SW_SHOW);
    }
}

void MyTable::Close() {
    if (hWndTable) {
        DestroyWindow(hWndTable);
        hWndTable = nullptr;
        hWndListView = nullptr;
    }
}

bool MyTable::IsVisible() const {
    return hWndTable && IsWindowVisible(hWndTable);
}

void MyTable::AddRow(const wchar_t* name, long x1, long y1, long x2, long y2) {
    if (!hWndListView) return;

    int row = (int)SendMessageW(hWndListView, LVM_GETITEMCOUNT, 0, 0);

    LVITEMW lvi = { 0 };
    lvi.mask = LVIF_TEXT;
    lvi.iItem = row;
    lvi.iSubItem = 0;
    lvi.pszText = (LPWSTR)name;
    SendMessageW(hWndListView, LVM_INSERTITEMW, 0, (LPARAM)&lvi);

    wchar_t buf[32];
    long coords[] = { x1, y1, x2, y2 };
    for (int i = 0; i < 4; i++) {
        swprintf(buf, 32, L"%ld", coords[i]);
        LVITEMW subItem = { 0 };
        subItem.iSubItem = i + 1;
        subItem.pszText = buf;
        SendMessageW(hWndListView, LVM_SETITEMTEXTW, row, (LPARAM)&subItem);
    }
}

void MyTable::RemoveRow(int index) {
    if (hWndListView && index >= 0) {
        SendMessageW(hWndListView, LVM_DELETEITEM, index, 0);
    }
}

void MyTable::Clear() {
    if (hWndListView) {
        SendMessageW(hWndListView, LVM_DELETEALLITEMS, 0, 0);
    }
}

LRESULT CALLBACK MyTable::TableWndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    MyTable* pThis = (MyTable*)GetWindowLongPtrW(hWnd, GWLP_USERDATA);

    switch (message) {
    case WM_CREATE: {
        LPCREATESTRUCTW pcs = (LPCREATESTRUCTW)lParam;
        SetWindowLongPtrW(hWnd, GWLP_USERDATA, (LONG_PTR)pcs->lpCreateParams);
        break;
    }
    case WM_SIZE:
        if (pThis && pThis->hWndListView) {
            RECT rc;
            GetClientRect(hWnd, &rc);
            MoveWindow(pThis->hWndListView, 0, 0, rc.right, rc.bottom, TRUE);
        }
        break;

    case WM_NOTIFY:
        if (pThis) {
            LPNMHDR pnmh = (LPNMHDR)lParam;
            if (pnmh->idFrom == 1001) {
                if (pnmh->code == NM_CLICK) {
                    LPNMITEMACTIVATE lpnmitem = (LPNMITEMACTIVATE)lParam;
                    if (pThis->onSelectCallback) {
                        pThis->onSelectCallback(lpnmitem->iItem);
                    }
                } else if (pnmh->code == NM_DBLCLK) {
                    LPNMITEMACTIVATE lpnmitem = (LPNMITEMACTIVATE)lParam;
                    if (lpnmitem->iItem >= 0 && pThis->onDeleteCallback) {
                        pThis->onDeleteCallback(lpnmitem->iItem);
                    }
                }
            }
        }
        break;

    case WM_CLOSE:
        ShowWindow(hWnd, SW_HIDE);
        return 0;
    }
    return DefWindowProcW(hWnd, message, wParam, lParam);
}