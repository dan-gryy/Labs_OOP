#pragma once
#include <windows.h>

class Shape {
protected:
    long xs1, ys1, xs2, ys2;
public:
    virtual ~Shape() {}
    void Set(long x1, long y1, long x2, long y2);
    long GetX1() const { return xs1; }
    long GetY1() const { return ys1; }
    long GetX2() const { return xs2; }
    long GetY2() const { return ys2; }
    virtual const wchar_t* GetName() const = 0;
    virtual void Show(HDC hdc, bool isSelected = false) = 0;
    virtual Shape* Clone() const = 0;
};

class PointShape : public virtual Shape {
public:
    const wchar_t* GetName() const override { return L"Крапка"; }
    void Show(HDC hdc, bool isSelected = false) override;
    Shape* Clone() const override { return new PointShape(*this); }
};

class LineShape : public virtual Shape {
public:
    const wchar_t* GetName() const override { return L"Лінія"; }
    void Show(HDC hdc, bool isSelected = false) override;
    Shape* Clone() const override { return new LineShape(*this); }
};

class RectShape : public virtual Shape {
public:
    const wchar_t* GetName() const override { return L"Прямокутник"; }
    void Show(HDC hdc, bool isSelected = false) override;
    Shape* Clone() const override { return new RectShape(*this); }
};

class EllipseShape : public virtual Shape {
public:
    const wchar_t* GetName() const override { return L"Еліпс"; }
    void Show(HDC hdc, bool isSelected = false) override;
    Shape* Clone() const override { return new EllipseShape(*this); }
};

class LineOOShape : public LineShape, public EllipseShape {
public:
    const wchar_t* GetName() const override { return L"Лінія з кружечками"; }
    void Show(HDC hdc, bool isSelected = false) override;
    Shape* Clone() const override { return new LineOOShape(*this); }
};

class CubeShape : public RectShape, public LineShape {
public:
    const wchar_t* GetName() const override { return L"Каркас куба"; }
    void Show(HDC hdc, bool isSelected = false) override;
    Shape* Clone() const override { return new CubeShape(*this); }
};