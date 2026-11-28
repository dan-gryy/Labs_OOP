#pragma once
#include <windows.h>

class Shape {
protected:
    long xs1, ys1, xs2, ys2;
public:
    virtual ~Shape() {}
    void Set(long x1, long y1, long x2, long y2);
    virtual void Show(HDC hdc) = 0;
    virtual Shape* Clone() const = 0;
};

class PointShape : public virtual Shape {
public:
    void Show(HDC hdc) override;
    Shape* Clone() const override { return new PointShape(*this); }
};

class LineShape : public virtual Shape {
public:
    void Show(HDC hdc) override;
    Shape* Clone() const override { return new LineShape(*this); }
};

class RectShape : public virtual Shape {
public:
    void Show(HDC hdc) override;
    Shape* Clone() const override { return new RectShape(*this); }
};

class EllipseShape : public virtual Shape {
public:
    void Show(HDC hdc) override;
    Shape* Clone() const override { return new EllipseShape(*this); }
};

class LineOOShape : public LineShape, public EllipseShape {
public:
    void Show(HDC hdc) override;
    Shape* Clone() const override { return new LineOOShape(*this); }
};

class CubeShape : public RectShape, public LineShape {
public:
    void Show(HDC hdc) override;
    Shape* Clone() const override { return new CubeShape(*this); }
};