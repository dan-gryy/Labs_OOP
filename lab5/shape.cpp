#include "shape.h"

void Shape::Set(long x1, long y1, long x2, long y2) {
    xs1 = x1;
    ys1 = y1;
    xs2 = x2;
    ys2 = y2;
}

void PointShape::Show(HDC hdc, bool isSelected) {
    if (isSelected) {
        HPEN hPen = CreatePen(PS_SOLID, 2, RGB(255, 0, 0));
        HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
        Ellipse(hdc, xs1 - 3, ys1 - 3, xs1 + 3, ys1 + 3);
        SelectObject(hdc, hOldPen);
        DeleteObject(hPen);
    } else {
        SetPixel(hdc, xs1, ys1, RGB(0, 0, 0));
    }
}

void LineShape::Show(HDC hdc, bool isSelected) {
    HPEN hPen = CreatePen(PS_SOLID, isSelected ? 2 : 1, isSelected ? RGB(255, 0, 0) : RGB(0, 0, 0));
    HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);

    MoveToEx(hdc, xs1, ys1, NULL);
    LineTo(hdc, xs2, ys2);

    SelectObject(hdc, hOldPen);
    DeleteObject(hPen);
}

void RectShape::Show(HDC hdc, bool isSelected) {
    HPEN hPen = CreatePen(PS_SOLID, isSelected ? 2 : 1, isSelected ? RGB(255, 0, 0) : RGB(0, 0, 0));
    HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
    HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));

    long left = 2 * xs1 - xs2;
    long top = 2 * ys1 - ys2;
    Rectangle(hdc, left, top, xs2, ys2);

    SelectObject(hdc, hOldBrush);
    SelectObject(hdc, hOldPen);
    DeleteObject(hPen);
}

void EllipseShape::Show(HDC hdc, bool isSelected) {
    HPEN hPen = CreatePen(PS_SOLID, isSelected ? 2 : 1, isSelected ? RGB(255, 0, 0) : RGB(0, 0, 0));
    HBRUSH hBrush = CreateSolidBrush(RGB(135, 206, 250));

    HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
    HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, hBrush);

    Ellipse(hdc, xs1, ys1, xs2, ys2);

    SelectObject(hdc, hOldBrush);
    SelectObject(hdc, hOldPen);
    DeleteObject(hBrush);
    DeleteObject(hPen);
}

void LineOOShape::Show(HDC hdc, bool isSelected) {
    long x1 = xs1, y1 = ys1, x2 = xs2, y2 = ys2;
    long r = 10;

    LineShape::Show(hdc, isSelected);

    Set(x1 - r, y1 - r, x1 + r, y1 + r);
    EllipseShape::Show(hdc, isSelected);

    Set(x2 - r, y2 - r, x2 + r, y2 + r);
    EllipseShape::Show(hdc, isSelected);

    Set(x1, y1, x2, y2);
}

void CubeShape::Show(HDC hdc, bool isSelected) {
    long x1 = xs1, y1 = ys1, x2 = xs2, y2 = ys2;
    long dx = (x2 - x1) / 3;
    long dy = (y2 - y1) / 3;

    RectShape::Show(hdc, isSelected);

    Set(x1 + dx, y1 - dy, x2 + dx, y2 - dy);
    RectShape::Show(hdc, isSelected);

    long l1 = 2 * x1 - x2;
    long t1 = 2 * y1 - y2;
    long l2 = l1 + dx;
    long t2 = t1 - dy;

    Set(l1, t1, l2, t2);
    LineShape::Show(hdc, isSelected);

    Set(x2, t1, x2 + dx, t2);
    LineShape::Show(hdc, isSelected);

    Set(l1, y2, l2, y2 - dy);
    LineShape::Show(hdc, isSelected);

    Set(x2, y2, x2 + dx, y2 - dy);
    LineShape::Show(hdc, isSelected);

    Set(x1, y1, x2, y2);
}   