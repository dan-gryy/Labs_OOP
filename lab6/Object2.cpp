#include <windows.h>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <cstdio>

struct TaskData {
    int nPoint;
    int xMin;
    int xMax;
    int yMin;
    int yMax;
};

struct Pt {
    int x, y;
};

TaskData g_data = { 0, 0, 0, 0, 0 };
std::vector<Pt> g_pts;
UINT WM_START_GEN = 0;
UINT WM_DONE_GEN = 0;

void GenerateAndCopy(HWND hWnd) {
    g_pts.clear();
    std::wstring clipText;
    wchar_t row[64];

    for (int i = 0; i < g_data.nPoint; i++) {
        int x = g_data.xMin + rand() % (g_data.xMax - g_data.xMin + 1);
        int y = g_data.yMin + rand() % (g_data.yMax - g_data.yMin + 1);
        g_pts.push_back({ x, y });

        swprintf(row, 64, L"%d\t%d\r\n", x, y);
        clipText += row;
    }

    if (OpenClipboard(hWnd)) {
        EmptyClipboard();
        size_t sz = (clipText.size() + 1) * sizeof(wchar_t);
        HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, sz);
        if (hMem) {
            void* pMem = GlobalLock(hMem);
            if (pMem) {
                memcpy(pMem, clipText.c_str(), sz);
                GlobalUnlock(hMem);
                SetClipboardData(CF_UNICODETEXT, hMem);
            }
        }
        CloseClipboard();
    }
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (WM_START_GEN != 0 && msg == WM_START_GEN) {
        GenerateAndCopy(hWnd);
        InvalidateRect(hWnd, NULL, TRUE);
        PostMessageW((HWND)wParam, WM_DONE_GEN, (WPARAM)hWnd, 0);
        return 0;
    }

    switch (msg) {
    case WM_CREATE:
        srand((unsigned)time(NULL));
        WM_START_GEN = RegisterWindowMessageW(L"APP_START_GEN");
        WM_DONE_GEN = RegisterWindowMessageW(L"APP_DONE_GEN");
        break;

    case WM_COPYDATA: {
        PCOPYDATASTRUCT pCds = (PCOPYDATASTRUCT)lParam;
        if (pCds && pCds->cbData == sizeof(TaskData)) {
            memcpy(&g_data, pCds->lpData, sizeof(TaskData));
        }
        return TRUE;
    }

    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        TextOutW(hdc, 15, 10, L"Згенеровані точки (x, y):", 25);

        wchar_t line[64];
        int yPos = 35;
        for (size_t i = 0; i < g_pts.size(); i++) {
            swprintf(line, 64, L"%d) x = %d, y = %d", (int)i + 1, g_pts[i].x, g_pts[i].y);
            TextOutW(hdc, 15, yPos, line, (int)wcslen(line));
            yPos += 20;
        }
        EndPaint(hWnd, &ps);
        break;
    }

    case WM_DESTROY:
        PostQuitMessage(0);
        break;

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
    wc.lpszClassName = L"Obj2Class";
    RegisterClassW(&wc);

    HWND hWnd = CreateWindowW(L"Obj2Class", L"Object2", WS_OVERLAPPEDWINDOW,
        50, 270, 320, 400, NULL, NULL, hInst, NULL);
    ShowWindow(hWnd, nCmd);

    MSG msg;
    while (GetMessageW(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return 0;
}