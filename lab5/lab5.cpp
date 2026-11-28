#include <windows.h>
#include "resource.h"
#include "my_editor.h"

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    MyEditor* pEditor = MyEditor::getInstance();

    switch (message) {
    case WM_CREATE:
        pEditor->OnCreate(hWnd);
        break;

    case WM_SIZE:
        pEditor->OnSize(hWnd);
        break;

    case WM_NOTIFY:
        pEditor->OnNotify(hWnd, wParam, lParam);
        break;

    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case IDM_POINT:   pEditor->Start(hWnd, new PointShape(), IDM_POINT); break;
        case IDM_LINE:    pEditor->Start(hWnd, new LineShape(), IDM_LINE); break;
        case IDM_RECT:    pEditor->Start(hWnd, new RectShape(), IDM_RECT); break;
        case IDM_ELLIPSE: pEditor->Start(hWnd, new EllipseShape(), IDM_ELLIPSE); break;
        case IDM_LINEOO:  pEditor->Start(hWnd, new LineOOShape(), IDM_LINEOO); break;
        case IDM_CUBE:    pEditor->Start(hWnd, new CubeShape(), IDM_CUBE); break;
        case IDM_TABLE:   pEditor->ToggleTable(); break;
        case IDM_SAVE:
            pEditor->SaveToCSV();
            MessageBoxW(hWnd, L"Дані збережено у файл objects.csv", L"Збереження", MB_OK | MB_ICONINFORMATION);
            break;
        case IDM_ABOUT:
            MessageBoxW(hWnd, L"Лабораторна робота №5\nВаріант 8 (Singleton)", L"Про програму", MB_OK | MB_ICONINFORMATION);
            break;
        case IDM_EXIT:
            DestroyWindow(hWnd);
            break;
        default:
            return DefWindowProcW(hWnd, message, wParam, lParam);
        }
        break;

    case WM_LBUTTONDOWN:
        pEditor->OnLBdown(hWnd);
        break;

    case WM_MOUSEMOVE:
        pEditor->OnMouseMove(hWnd);
        break;

    case WM_LBUTTONUP:
        pEditor->OnLBup(hWnd);
        break;

    case WM_PAINT:
        pEditor->OnPaint(hWnd);
        break;

    case WM_DESTROY:
        MyEditor::destroyInstance();
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProcW(hWnd, message, wParam, lParam);
    }
    return 0;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    WNDCLASSEXW wcex = { 0 };
    wcex.cbSize = sizeof(WNDCLASSEXW);
    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProc;
    wcex.hInstance = hInstance;
    wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_LAB5);
    wcex.lpszClassName = L"Lab5WindowClass";

    RegisterClassExW(&wcex);

    HWND hWnd = CreateWindowW(
        L"Lab5WindowClass",
        L"OOP_lab5",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, 0, 800, 600,
        nullptr, nullptr, hInstance, nullptr
    );

    if (!hWnd) return 0;

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    MSG msg;
    while (GetMessage(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return (int)msg.wParam;
}