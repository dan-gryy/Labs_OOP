#include <windows.h>
#include <vector>
#include <algorithm>
#include <cstdio>
#include <cwchar>

struct Pt {
    int x, y;
};

std::vector<Pt> g_pts;
UINT WM_DRAW_GRAPH = 0;

void LoadPointsFromClipboard(HWND hWnd) {
    g_pts.clear();
    if (!OpenClipboard(hWnd)) return;

    HANDLE hClip = GetClipboardData(CF_UNICODETEXT);
    if (hClip) {
        wchar_t* text = (wchar_t*)GlobalLock(hClip);
        if (text) {
            wchar_t* ctx = NULL;
            wchar_t* tok = wcstok_s(text, L"\r\n", &ctx);
            while (tok) {
                int x = 0, y = 0;
                if (swscanf_s(tok, L"%d %d", &x, &y) == 2) {
                    g_pts.push_back({ x, y });
                }
                tok = wcstok_s(NULL, L"\r\n", &ctx);
            }
            GlobalUnlock(hClip);
        }
    }
    CloseClipboard();

    std::sort(g_pts.begin(), g_pts.end(), [](const Pt& a, const Pt& b) {
        return a.x < b.x;
    });
}

void DrawChart(HDC hdc, RECT rc) {
    if (g_pts.empty()) return;

    int left = 55, right = rc.right - 25;
    int top = 25, bottom = rc.bottom - 40;
    int w = right - left;
    int h = bottom - top;
    if (w <= 40 || h <= 40) return;

    int minX = 0, maxX = 0, minY = 0, maxY = 0;
    for (size_t i = 0; i < g_pts.size(); i++) {
        if (g_pts[i].x < minX) minX = g_pts[i].x;
        if (g_pts[i].x > maxX) maxX = g_pts[i].x;
        if (g_pts[i].y < minY) minY = g_pts[i].y;
        if (g_pts[i].y > maxY) maxY = g_pts[i].y;
    }
    if (maxX == minX) { minX--; maxX++; }
    if (maxY == minY) { minY--; maxY++; }

    int x0 = left + (int)((0.0 - minX) / (maxX - minX) * w);
    int y0 = bottom - (int)((0.0 - minY) / (maxY - minY) * h);

    SetBkMode(hdc, TRANSPARENT);

    HPEN penAxis = CreatePen(PS_SOLID, 2, RGB(0, 0, 0));
    HPEN oldPen = (HPEN)SelectObject(hdc, penAxis);

    MoveToEx(hdc, left, y0, NULL);
    LineTo(hdc, right, y0);
    MoveToEx(hdc, x0, top, NULL);
    LineTo(hdc, x0, bottom);

    TextOutW(hdc, right + 5, y0 - 8, L"X", 1);
    TextOutW(hdc, x0 + 5, top - 15, L"Y", 1);

    wchar_t num[16];
    for (int i = 0; i <= 4; i++) {
        int vx = minX + (maxX - minX) * i / 4;
        int sx = left + (int)((double)(vx - minX) / (maxX - minX) * w);
        MoveToEx(hdc, sx, y0 - 3, NULL);
        LineTo(hdc, sx, y0 + 3);
        swprintf(num, 16, L"%d", vx);
        TextOutW(hdc, sx - 8, y0 + 6, num, (int)wcslen(num));

        int vy = minY + (maxY - minY) * i / 4;
        int sy = bottom - (int)((double)(vy - minY) / (maxY - minY) * h);
        MoveToEx(hdc, x0 - 3, sy, NULL);
        LineTo(hdc, x0 + 3, sy);
        if (vy != 0) {
            swprintf(num, 16, L"%d", vy);
            TextOutW(hdc, x0 - 35, sy - 7, num, (int)wcslen(num));
        }
    }

    HPEN penGraph = CreatePen(PS_SOLID, 2, RGB(0, 100, 220));
    SelectObject(hdc, penGraph);

    for (size_t i = 0; i < g_pts.size(); i++) {
        int sx = left + (int)((double)(g_pts[i].x - minX) / (maxX - minX) * w);
        int sy = bottom - (int)((double)(g_pts[i].y - minY) / (maxY - minY) * h);
        if (i == 0) MoveToEx(hdc, sx, sy, NULL);
        else LineTo(hdc, sx, sy);
        Ellipse(hdc, sx - 3, sy - 3, sx + 3, sy + 3);
    }

    SelectObject(hdc, oldPen);
    DeleteObject(penGraph);
    DeleteObject(penAxis);
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (WM_DRAW_GRAPH != 0 && msg == WM_DRAW_GRAPH) {
        LoadPointsFromClipboard(hWnd);
        InvalidateRect(hWnd, NULL, TRUE);
        return 0;
    }

    switch (msg) {
    case WM_CREATE:
        WM_DRAW_GRAPH = RegisterWindowMessageW(L"APP_DRAW_GRAPH");
        break;

    case WM_SIZE:
        InvalidateRect(hWnd, NULL, TRUE);
        break;

    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        RECT rc;
        GetClientRect(hWnd, &rc);
        DrawChart(hdc, rc);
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
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.hCursor = LoadCursorW(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = L"Obj3Class";
    RegisterClassW(&wc);

    HWND hWnd = CreateWindowW(L"Obj3Class", L"Object3", WS_OVERLAPPEDWINDOW,
        400, 50, 700, 550, NULL, NULL, hInst, NULL);
    ShowWindow(hWnd, nCmd);

    MSG msg;
    while (GetMessageW(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return 0;
}