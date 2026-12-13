#include <windows.h>
#include <cstdio>
#include "resource.h"

struct TaskData {
    int nPoint;
    int xMin;
    int xMax;
    int yMin;
    int yMax;
};

TaskData g_data = { 10, -50, 50, -50, 50 };
UINT WM_START_GEN = 0;
UINT WM_DONE_GEN = 0;
UINT WM_DRAW_GRAPH = 0;

HWND StartOrFindApp(const wchar_t* wndClass, const wchar_t* exeFile) {
    HWND hFound = FindWindowW(wndClass, NULL);
    if (hFound) return hFound;

    wchar_t fullPath[MAX_PATH];
    GetModuleFileNameW(NULL, fullPath, MAX_PATH);
    wchar_t* p = wcsrchr(fullPath, L'\\');
    if (p) *(p + 1) = L'\0';
    wcscat_s(fullPath, exeFile);

    STARTUPINFOW si = { sizeof(si) };
    PROCESS_INFORMATION pi = { 0 };
    if (CreateProcessW(fullPath, NULL, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
        for (int i = 0; i < 40; i++) {
            Sleep(50);
            hFound = FindWindowW(wndClass, NULL);
            if (hFound) break;
        }
    }
    return hFound;
}

INT_PTR CALLBACK DlgProc(HWND hDlg, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_INITDIALOG) {
        SetDlgItemInt(hDlg, IDC_NPOINT, g_data.nPoint, TRUE);
        SetDlgItemInt(hDlg, IDC_XMIN, g_data.xMin, TRUE);
        SetDlgItemInt(hDlg, IDC_XMAX, g_data.xMax, TRUE);
        SetDlgItemInt(hDlg, IDC_YMIN, g_data.yMin, TRUE);
        SetDlgItemInt(hDlg, IDC_YMAX, g_data.yMax, TRUE);
        return TRUE;
    }
    if (msg == WM_COMMAND) {
        if (LOWORD(wParam) == IDOK) {
            BOOL ok1, ok2, ok3, ok4, ok5;
            int n = GetDlgItemInt(hDlg, IDC_NPOINT, &ok1, TRUE);
            int x1 = GetDlgItemInt(hDlg, IDC_XMIN, &ok2, TRUE);
            int x2 = GetDlgItemInt(hDlg, IDC_XMAX, &ok3, TRUE);
            int y1 = GetDlgItemInt(hDlg, IDC_YMIN, &ok4, TRUE);
            int y2 = GetDlgItemInt(hDlg, IDC_YMAX, &ok5, TRUE);

            if (!ok1 || !ok2 || !ok3 || !ok4 || !ok5 || n < 2 || x1 >= x2 || y1 >= y2) {
                MessageBoxW(hDlg, L"Некоректні параметри!", L"Помилка", MB_OK | MB_ICONERROR);
                return TRUE;
            }
            g_data = { n, x1, x2, y1, y2 };
            EndDialog(hDlg, IDOK);
            return TRUE;
        }
        if (LOWORD(wParam) == IDCANCEL) {
            EndDialog(hDlg, IDCANCEL);
            return TRUE;
        }
    }
    return FALSE;
}

void PlaceWindows(HWND hMain, HWND hObj2, HWND hObj3) {
    RECT rc;
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &rc, 0);
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;

    SetWindowPos(hMain, HWND_TOP, rc.left, rc.top, w / 3, h / 3, SWP_NOACTIVATE);
    if (hObj2) SetWindowPos(hObj2, HWND_TOP, rc.left, rc.top + h / 3, w / 3, h * 2 / 3, SWP_SHOWWINDOW | SWP_NOACTIVATE);
    if (hObj3) SetWindowPos(hObj3, HWND_TOP, rc.left + w / 3, rc.top, w * 2 / 3, h, SWP_SHOWWINDOW | SWP_NOACTIVATE);
    SetForegroundWindow(hMain);
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (WM_DONE_GEN != 0 && msg == WM_DONE_GEN) {
        HWND hObj2 = FindWindowW(L"Obj2Class", NULL);
        HWND hObj3 = StartOrFindApp(L"Obj3Class", L"Object3.exe");
        if (hObj3) {
            PostMessageW(hObj3, WM_DRAW_GRAPH, (WPARAM)hWnd, 0);
            PlaceWindows(hWnd, hObj2, hObj3);
        }
        InvalidateRect(hWnd, NULL, TRUE);
        return 0;
    }

    switch (msg) {
    case WM_CREATE:
        WM_START_GEN = RegisterWindowMessageW(L"APP_START_GEN");
        WM_DONE_GEN = RegisterWindowMessageW(L"APP_DONE_GEN");
        WM_DRAW_GRAPH = RegisterWindowMessageW(L"APP_DRAW_GRAPH");
        break;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDM_START) {
            if (DialogBoxW(GetModuleHandleW(NULL), MAKEINTRESOURCEW(IDD_INPUT), hWnd, DlgProc) == IDOK) {
                HWND hObj2 = StartOrFindApp(L"Obj2Class", L"Object2.exe");
                if (hObj2) {
                    COPYDATASTRUCT cds = { 1, sizeof(TaskData), &g_data };
                    SendMessageW(hObj2, WM_COPYDATA, (WPARAM)hWnd, (LPARAM)&cds);
                    PostMessageW(hObj2, WM_START_GEN, (WPARAM)hWnd, 0);
                }
            }
        } else if (LOWORD(wParam) == IDM_EXIT) {
            DestroyWindow(hWnd);
        }
        break;

    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        wchar_t info[128];
        swprintf(info, 128, L"Точок: %d | X: [%d..%d] | Y: [%d..%d]",
            g_data.nPoint, g_data.xMin, g_data.xMax, g_data.yMin, g_data.yMax);
        TextOutW(hdc, 15, 20, L"Lab6: Головний менеджер", 23);
        TextOutW(hdc, 15, 45, info, (int)wcslen(info));
        EndPaint(hWnd, &ps);
        break;
    }

    case WM_DESTROY: {
        HWND h2 = FindWindowW(L"Obj2Class", NULL);
        if (h2) PostMessageW(h2, WM_CLOSE, 0, 0);
        HWND h3 = FindWindowW(L"Obj3Class", NULL);
        if (h3) PostMessageW(h3, WM_CLOSE, 0, 0);
        PostQuitMessage(0);
        break;
    }

    default:
        return DefWindowProcW(hWnd, msg, wParam, lParam);
    }
    return 0;
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int nCmd) {
    WNDCLASSW wc = { 0 };
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.hCursor = LoadCursorW(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszMenuName = MAKEINTRESOURCEW(IDR_MENU1);
    wc.lpszClassName = L"Lab6MainClass";
    RegisterClassW(&wc);

    HWND hWnd = CreateWindowW(L"Lab6MainClass", L"Lab6", WS_OVERLAPPEDWINDOW,
        50, 50, 400, 200, NULL, NULL, hInst, NULL);
    ShowWindow(hWnd, nCmd);

    MSG msg;
    while (GetMessageW(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return 0;
}