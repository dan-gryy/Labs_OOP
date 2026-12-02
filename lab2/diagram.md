# Лабораторна робота №2

```mermaid
erDiagram
    LAB2_WND ||--|| SHAPE_EDITOR : "володіє"
    EDITOR ||--|| SHAPE_EDITOR : "успадковує"
    SHAPE_EDITOR ||--o{ SHAPE : "зберігає у pcshape[108]"
    SHAPE ||--|| POINT_SHAPE : "реалізує"
    SHAPE ||--|| LINE_SHAPE : "реалізує"
    SHAPE ||--|| RECT_SHAPE : "реалізує"
    SHAPE ||--|| ELLIPSE_SHAPE : "реалізує"

    LAB2_WND {
        HWND hWnd
        LRESULT WndProc
    }
    EDITOR {
        void OnLBdown
        void OnLBup
        void OnMouseMove
        void OnPaint
    }
    SHAPE_EDITOR {
        int N_108
        Shape_arr pcshape
        int count
        int currentType
        long x1_y1_x2_y2
        bool isDrawing
    }
    SHAPE {
        long xs1
        long ys1
        long xs2
        long ys2
        void Set
        void Show
    }
    POINT_SHAPE {
        void Show
    }
    LINE_SHAPE {
        void Show
    }
    RECT_SHAPE {
        void Show
    }
    ELLIPSE_SHAPE {
        void Show
    }
```