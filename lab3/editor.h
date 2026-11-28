#pragma once
#include <windows.h>
#include <commctrl.h>
#include "shape.h"

enum ShapeType {
    SHAPE_POINT = 1,
    SHAPE_LINE,
    SHAPE_RECT,
    SHAPE_ELLIPSE
};

class Editor {
public:
    virtual ~Editor() {}
    virtual void OnLBdown(HWND hWnd) = 0;
    virtual void OnLBup(HWND hWnd) = 0;
    virtual void OnMouseMove(HWND hWnd) = 0;
    virtual void OnPaint(HWND hWnd) = 0;
};

class ShapeEditor : public Editor {
private:
    static const int N = 109;
    Shape** pcshape;
    int count;
    int currentType;
    long x1, y1, x2, y2;
    bool isDrawing;
    HWND hWndToolbar;

    void DrawRubberBand(HWND hWnd);
    void UpdateTitleAndToolbar(HWND hWnd);
    HBITMAP CreateIconsBitmap(HDC hdc);

public:
    ShapeEditor();
    ~ShapeEditor();

    void Start(HWND hWnd, int type);

    void OnCreate(HWND hWnd);
    void OnSize(HWND hWnd);
    void OnNotify(HWND hWnd, WPARAM wParam, LPARAM lParam);
    void OnLBdown(HWND hWnd) override;
    void OnLBup(HWND hWnd) override;
    void OnMouseMove(HWND hWnd) override;
    void OnPaint(HWND hWnd) override;
};