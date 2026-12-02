# Лабораторна робота №3

```mermaid
erDiagram
    LAB3_WND ||--|| SHAPE_EDITOR : "володіє"
    EDITOR ||--|| SHAPE_EDITOR : "успадковує"
    SHAPE_EDITOR ||--|| TOOLBAR : "створює hWndToolbar"
    SHAPE_EDITOR ||--o{ SHAPE : "динамічний Shape**[109]"
    SHAPE ||--|| POINT_SHAPE : "реалізує"
    SHAPE ||--|| LINE_SHAPE : "реалізує"
    SHAPE ||--|| RECT_SHAPE : "реалізує"
    SHAPE ||--|| ELLIPSE_SHAPE : "реалізує"

    LAB3_WND {
        HWND hWnd
        LRESULT WndProc
    }
    TOOLBAR {
        HWND hWndToolbar
        HBITMAP hBmp_64x16
        TBBUTTON tbb_4
    }
    EDITOR {
        void OnLBdown
        void OnLBup
        void OnMouseMove
        void OnPaint
    }
    SHAPE_EDITOR {
        int N_109
        Shape_ptr_ptr pcshape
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