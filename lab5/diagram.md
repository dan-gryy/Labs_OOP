# Лабораторна робота №5

```mermaid
erDiagram
    LAB5_WND ||--|| MY_EDITOR : "отримує getInstance()"
    MY_EDITOR ||--|| MY_EDITOR : "pInstance (Singleton)"
    MY_EDITOR ||--|| MY_TABLE : "композиція table"
    MY_TABLE }o--|| MY_EDITOR : "Callback Select/Delete"
    MY_EDITOR ||--o{ CSV_FILE : "експортує objects.csv"
    MY_EDITOR ||--o{ SHAPE : "зберігає у pcshape[109]"
    SHAPE ||--|| POINT_SHAPE : "virtual"
    SHAPE ||--|| LINE_SHAPE : "virtual"
    SHAPE ||--|| RECT_SHAPE : "virtual"
    SHAPE ||--|| ELLIPSE_SHAPE : "virtual"
    LINE_SHAPE ||--|| LINEOO_SHAPE : "успадковує"
    ELLIPSE_SHAPE ||--|| LINEOO_SHAPE : "успадковує"
    RECT_SHAPE ||--|| CUBE_SHAPE : "успадковує"
    LINE_SHAPE ||--|| CUBE_SHAPE : "успадковує"

    LAB5_WND {
        HWND hWnd
        LRESULT WndProc
    }
    MY_EDITOR {
        MyEditor_ptr pInstance
        int N_109
        Shape_ptr_ptr pcshape
        int count
        int selectedIndex
        Shape_ptr currentPrototype
        int currentId
    }
    MY_TABLE {
        HWND hWndTable
        HWND hWndListView
        HWND hWndParent
        function onSelectCallback
        function onDeleteCallback
    }
    CSV_FILE {
        wstring Nazva
        long x1
        long y1
        long x2
        long y2
    }
    SHAPE {
        long xs1
        long ys1
        long xs2
        long ys2
        wchar_ptr GetName
        void Show
        Shape_ptr Clone
    }
    POINT_SHAPE {
        wchar_ptr GetName
    }
    LINE_SHAPE {
        wchar_ptr GetName
    }
    RECT_SHAPE {
        wchar_ptr GetName
    }
    ELLIPSE_SHAPE {
        wchar_ptr GetName
    }
    LINEOO_SHAPE {
        wchar_ptr GetName
    }
    CUBE_SHAPE {
        wchar_ptr GetName
    }
```