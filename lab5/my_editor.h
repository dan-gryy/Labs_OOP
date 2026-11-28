#pragma once
#include <windows.h>
#include <commctrl.h>
#include "shape.h"
#include "my_table.h"

class MyEditor {
private:
    static MyEditor* pInstance;

    static const int N = 109;
    Shape** pcshape;
    int count;
    int selectedIndex;
    Shape* currentPrototype;
    int currentId;
    long x1, y1, x2, y2;
    bool isDrawing;
    HWND hWndMain;
    HWND hWndToolbar;
    MyTable table;

    MyEditor();
    ~MyEditor();

    void DrawRubberBand(HWND hWnd);
    void UpdateTitleAndToolbar(HWND hWnd);
    HBITMAP CreateIconsBitmap(HDC hdc);

public:
    MyEditor(const MyEditor&) = delete;
    MyEditor& operator=(const MyEditor&) = delete;

    static MyEditor* getInstance();
    static void destroyInstance();

    void Start(HWND hWnd, Shape* prototype, int id);
    void ToggleTable();
    void SaveToCSV();

    void OnCreate(HWND hWnd);
    void OnSize(HWND hWnd);
    void OnNotify(HWND hWnd, WPARAM wParam, LPARAM lParam);
    void OnLBdown(HWND hWnd);
    void OnLBup(HWND hWnd);
    void OnMouseMove(HWND hWnd);
    void OnPaint(HWND hWnd);
};