# Лабораторна робота №1

```mermaid
erDiagram
    LAB1_MAIN ||--|| MODULE1 : "викликає RunModule1()"
    LAB1_MAIN ||--|| MODULE2 : "викликає RunModule2()"
    MODULE1 ||--|| DIALOG1 : "керує IDD_DIALOG1"
    MODULE2 ||--|| DIALOG2 : "керує IDD_DIALOG2"
    DIALOG2 ||--|| SCROLL_DATA : "передає через LPARAM"

    LAB1_MAIN {
        wstring g_displayText
        HWND hwnd
        LRESULT WindowProc
    }
    MODULE1 {
        wstring RunModule1
        INT_PTR DlgProc1
    }
    DIALOG1 {
        int IDD_DIALOG1
        int IDC_EDIT_TEXT
    }
    MODULE2 {
        wstring RunModule2
        INT_PTR DlgProc2
    }
    DIALOG2 {
        int IDD_DIALOG2
        int IDC_SCROLLBAR
        int IDC_SCROLL_VAL
    }
    SCROLL_DATA {
        wstring_ptr resultText
        int currentValue
    }
```