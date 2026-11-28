#include <windows.h>
#include "resource.h"
#include "editor.h"

ShapeEditor editor;

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_CREATE:
        editor.OnCreate(hWnd);
        break;

    case WM_SIZE:
        editor.OnSize(hWnd);
        break;

    case WM_NOTIFY:
        editor.OnNotify(hWnd, wParam, lParam);
        break;

    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case IDM_POINT:   editor.Start(hWnd, SHAPE_POINT); break;
        case IDM_LINE:    editor.Start(hWnd, SHAPE_LINE); break;
        case IDM_RECT:    editor.Start(hWnd, SHAPE_RECT); break;
        case IDM_ELLIPSE: editor.Start(hWnd, SHAPE_ELLIPSE); break;
        case IDM_ABOUT:
            MessageBoxW(hWnd, L"Лабораторна робота №3\nВаріант 9", L"Про програму", MB_OK | MB_ICONINFORMATION);
            break;
        case IDM_EXIT:
            DestroyWindow(hWnd);
            break;
        default:
            return DefWindowProcW(hWnd, message, wParam, lParam);
        }
        break;

    case WM_LBUTTONDOWN:
        editor.OnLBdown(hWnd);
        break;

    case WM_MOUSEMOVE:
        editor.OnMouseMove(hWnd);
        break;

    case WM_LBUTTONUP:
        editor.OnLBup(hWnd);
        break;

    case WM_PAINT:
        editor.OnPaint(hWnd);
        break;

    case WM_DESTROY:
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
    wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_LAB3);
    wcex.lpszClassName = L"Lab3WindowClass";

    RegisterClassExW(&wcex);

    HWND hWnd = CreateWindowW(
        L"Lab3WindowClass",
        L"OOP_lab3",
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