    # Лабораторна робота №4

```mermaid
erDiagram
    LAB4_WND ||--|| MY_EDITOR : "керує pEditor"
    MY_EDITOR ||--|| TOOLBAR : "створює hWndToolbar"
    MY_EDITOR ||--|| SHAPE : "тримає currentPrototype"
    MY_EDITOR ||--o{ SHAPE : "зберігає у pcshape[109]"
    SHAPE ||--|| POINT_SHAPE : "virtual"
    SHAPE ||--|| LINE_SHAPE : "virtual"
    SHAPE ||--|| RECT_SHAPE : "virtual"
    SHAPE ||--|| ELLIPSE_SHAPE : "virtual"
    LINE_SHAPE ||--|| LINEOO_SHAPE : "успадковує"
    ELLIPSE_SHAPE ||--|| LINEOO_SHAPE : "успадковує"
    RECT_SHAPE ||--|| CUBE_SHAPE : "успадковує"
    LINE_SHAPE ||--|| CUBE_SHAPE : "успадковує"

    LAB4_WND {
        MyEditor_ptr pEditor
        LRESULT WndProc
    }
    TOOLBAR {
        HWND hWndToolbar
        HBITMAP hBmp_96x16
        TBBUTTON tbb_6
    }
    MY_EDITOR {
        int N_109
        Shape_ptr_ptr pcshape
        Shape_ptr currentPrototype
        int count
        int currentId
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
        Shape_ptr Clone
    }
    POINT_SHAPE {
        void Show
        Shape_ptr Clone
    }
    LINE_SHAPE {
        void Show
        Shape_ptr Clone
    }
    RECT_SHAPE {
        void Show
        Shape_ptr Clone
    }
    ELLIPSE_SHAPE {
        void Show
        Shape_ptr Clone
    }
    LINEOO_SHAPE {
        void Show
        Shape_ptr Clone
    }
    CUBE_SHAPE {
        void Show
        Shape_ptr Clone
    }
```