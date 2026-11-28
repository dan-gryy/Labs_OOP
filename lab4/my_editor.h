#pragma once
#include <windows.h>
#include <commctrl.h>
#include "shape.h"

class MyEditor {
private:
    static const int N = 109;
    Shape** pcshape;
    int count;
    Shape* currentPrototype;
    int currentId;
    long x1, y1, x2, y2;
    bool isDrawing;
    HWND hWndToolbar;

    void DrawRubberBand(HWND hWnd);
    void UpdateTitleAndToolbar(HWND hWnd);
    HBITMAP CreateIconsBitmap(HDC hdc);

public:
    MyEditor();
    ~MyEditor();

    void Start(HWND hWnd, Shape* prototype, int id);

    void OnCreate(HWND hWnd);
    void OnSize(HWND hWnd);
    void OnNotify(HWND hWnd, WPARAM wParam, LPARAM lParam);
    void OnLBdown(HWND hWnd);
    void OnLBup(HWND hWnd);
    void OnMouseMove(HWND hWnd);
    void OnPaint(HWND hWnd);
};