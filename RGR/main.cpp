#include <windows.h>
#include <commdlg.h>
#include "wizard.h"

#pragma comment(lib, "comdlg32.lib")

#define IDM_START      101
#define IDM_CHOOSE_CFG 102
#define IDM_EXIT       103
#define IDM_ABOUT      104

RegWizard g_wizard;

void BuildMenu(HWND hWnd) {
    HMENU hMenuBar = CreateMenu();
    HMENU hRegMenu = CreatePopupMenu();
    HMENU hHelpMenu = CreatePopupMenu();

    AppendMenuW(hRegMenu, MF_STRING, IDM_START, L"Почати реєстрацію");
    AppendMenuW(hRegMenu, MF_STRING, IDM_CHOOSE_CFG, L"Вибрати файл конфігурації...");
    AppendMenuW(hRegMenu, MF_SEPARATOR, 0, NULL);
    AppendMenuW(hRegMenu, MF_STRING, IDM_EXIT, L"Вихід");

    AppendMenuW(hHelpMenu, MF_STRING, IDM_ABOUT, L"Про програму");

    AppendMenuW(hMenuBar, MF_POPUP, (UINT_PTR)hRegMenu, L"Реєстрація");
    AppendMenuW(hMenuBar, MF_POPUP, (UINT_PTR)hHelpMenu, L"Довідка");

    SetMenu(hWnd, hMenuBar);
}

void ChooseConfigFile(HWND hWnd) {
    wchar_t fileBuf[MAX_PATH] = { 0 };
    OPENFILENAMEW ofn = { 0 };
    ofn.lStructSize = sizeof(OPENFILENAMEW);
    ofn.hwndOwner = hWnd;
    ofn.lpstrFilter = L"Конфігураційні файли (*.txt)\0*.txt\0Усі файли (*.*)\0*.*\0";
    ofn.lpstrFile = fileBuf;
    ofn.nMaxFile = MAX_PATH;
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST;

    if (GetOpenFileNameW(&ofn)) {
        g_wizard.SetConfigPath(fileBuf);
    }
}

LRESULT CALLBACK MainWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE:
        BuildMenu(hWnd);
        SetScrollRange(hWnd, SB_VERT, 0, 1000, TRUE);
        g_wizard.Init(hWnd);
        break;

    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case IDM_START:
            g_wizard.Start();
            break;
        case IDM_CHOOSE_CFG:
            ChooseConfigFile(hWnd);
            break;
        case IDM_ABOUT:
            MessageBoxW(
                hWnd,
                L"Розрахунково-графічна робота з ООП\n"
                L"Варіант 8: Послідовні панелі реєстрації\n"
                L"Виконав: Грищенко І. Є., група ІМ-54",
                L"Про програму",
                MB_OK | MB_ICONINFORMATION
            );
            break;
        case IDM_EXIT:
            DestroyWindow(hWnd);
            break;
        }
        break;

    case WM_VSCROLL:
        g_wizard.OnMainScroll(wParam);
        break;

    case WM_MOUSEWHEEL:
        g_wizard.OnMainWheel(GET_WHEEL_DELTA_WPARAM(wParam));
        break;

    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        RECT rc;
        GetClientRect(hWnd, &rc);
        g_wizard.PaintMain(hdc, rc);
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

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    WNDCLASSEXW wcex = { 0 };
    wcex.cbSize = sizeof(WNDCLASSEXW);
    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = MainWndProc;
    wcex.hInstance = hInstance;
    wcex.hCursor = LoadCursorW(NULL, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszClassName = L"MainRegWindowClass";

    RegisterClassExW(&wcex);

    HWND hWnd = CreateWindowW(
        L"MainRegWindowClass",
        L"РГР ООП — Реєстрація (Варіант 8)",
        WS_OVERLAPPEDWINDOW | WS_VSCROLL,
        140, 100, 720, 500,
        NULL, NULL, hInstance, NULL
    );

    if (!hWnd) return 0;

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    MSG msg;
    while (GetMessageW(&msg, NULL, 0, 0)) {
        HWND hWiz = g_wizard.GetWizardHwnd();
        if (hWiz && IsDialogMessageW(hWiz, &msg)) {
            continue;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    return (int)msg.wParam;
}
