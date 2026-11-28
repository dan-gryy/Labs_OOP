#include "shape.h"

void Shape::Set(long x1, long y1, long x2, long y2) {
    xs1 = x1;
    ys1 = y1;
    xs2 = x2;
    ys2 = y2;
}

void PointShape::Show(HDC hdc) {
    SetPixel(hdc, xs1, ys1, RGB(0, 0, 0));
}

void LineShape::Show(HDC hdc) {
    MoveToEx(hdc, xs1, ys1, NULL);
    LineTo(hdc, xs2, ys2);
}

void RectShape::Show(HDC hdc) {
    HPEN hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
    HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
    HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));

    long left = 2 * xs1 - xs2;
    long top = 2 * ys1 - ys2;
    Rectangle(hdc, left, top, xs2, ys2);

    SelectObject(hdc, hOldBrush);
    SelectObject(hdc, hOldPen);
    DeleteObject(hPen);
}

void EllipseShape::Show(HDC hdc) {
    HPEN hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
    HBRUSH hBrush = CreateSolidBrush(RGB(135, 206, 250));

    HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
    HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, hBrush);

    Ellipse(hdc, xs1, ys1, xs2, ys2);

    SelectObject(hdc, hOldBrush);
    SelectObject(hdc, hOldPen);
    DeleteObject(hBrush);
    DeleteObject(hPen);
}

void LineOOShape::Show(HDC hdc) {
    long x1 = xs1, y1 = ys1, x2 = xs2, y2 = ys2;
    long r = 10;

    LineShape::Show(hdc);

    Set(x1 - r, y1 - r, x1 + r, y1 + r);
    EllipseShape::Show(hdc);

    Set(x2 - r, y2 - r, x2 + r, y2 + r);
    EllipseShape::Show(hdc);

    Set(x1, y1, x2, y2);
}

void CubeShape::Show(HDC hdc) {
    long x1 = xs1, y1 = ys1, x2 = xs2, y2 = ys2;
    long dx = (x2 - x1) / 3;
    long dy = (y2 - y1) / 3;

    RectShape::Show(hdc);

    Set(x1 + dx, y1 - dy, x2 + dx, y2 - dy);
    RectShape::Show(hdc);

    long l1 = 2 * x1 - x2;
    long t1 = 2 * y1 - y2;
    long l2 = l1 + dx;
    long t2 = t1 - dy;

    Set(l1, t1, l2, t2);
    LineShape::Show(hdc);

    Set(x2, t1, x2 + dx, t2);
    LineShape::Show(hdc);

    Set(l1, y2, l2, y2 - dy);
    LineShape::Show(hdc);

    Set(x2, y2, x2 + dx, y2 - dy);
    LineShape::Show(hdc);

    Set(x1, y1, x2, y2);
}