#pragma once
#include <windows.h>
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
    static const int N = 108;
    Shape* pcshape[N];
    int count;
    int currentType;
    long x1, y1, x2, y2;
    bool isDrawing;

    void DrawRubberBand(HWND hWnd);

public:
    ShapeEditor();
    ~ShapeEditor();

    void Start(int type);
    int GetCurrentType() const { return currentType; }

    void OnLBdown(HWND hWnd) override;
    void OnLBup(HWND hWnd) override;
    void OnMouseMove(HWND hWnd) override;
    void OnPaint(HWND hWnd) override;
    void OnInitMenuPopup(HWND hWnd, WPARAM wParam);
};