# Розрахунково-графічна робота (Варіант 8)

## Діаграма #include-ієрархії модулів

```mermaid
flowchart TD
    subgraph Модулі_проєкту["Модулі проєкту"]
        main_cpp["main.cpp"]
        wizard_cpp["wizard.cpp"]
        wizard_h["wizard.h"]
        step_panels_cpp["step_panels.cpp"]
        step_panels_h["step_panels.h"]
        panel_cpp["panel.cpp"]
        panel_h["panel.h"]
    end

    subgraph Системні_бібліотеки["Заголовкові файли Win32 API та STL"]
        windows_h["&lt;windows.h&gt;"]
        commdlg_h["&lt;commdlg.h&gt;"]
        string_h["&lt;string&gt;"]
        vector_h["&lt;vector&gt;"]
        fstream_h["&lt;fstream&gt;"]
        sstream_h["&lt;sstream&gt;"]
        cstdio_h["&lt;cstdio&gt;"]
    end

    main_cpp -->|"#include"| wizard_h
    main_cpp -->|"#include"| windows_h
    main_cpp -->|"#include"| commdlg_h

    wizard_cpp -->|"#include"| wizard_h
    wizard_cpp -->|"#include"| step_panels_h
    wizard_cpp -->|"#include"| fstream_h
    wizard_cpp -->|"#include"| sstream_h
    wizard_cpp -->|"#include"| cstdio_h

    wizard_h -->|"#include"| panel_h
    wizard_h -->|"#include"| windows_h
    wizard_h -->|"#include"| string_h
    wizard_h -->|"#include"| vector_h

    step_panels_cpp -->|"#include"| step_panels_h
    step_panels_h -->|"#include"| panel_h

    panel_cpp -->|"#include"| panel_h
    panel_h -->|"#include"| windows_h
    panel_h -->|"#include"| string_h
    panel_h -->|"#include"| vector_h
```

## Діаграма класів

```mermaid
classDiagram
    class Panel {
        <<abstract>>
        #wstring title
        #vector~wstring~ fieldNames
        #vector~wstring~ values
        #vector~HWND~ editHandles
        #vector~HWND~ allHandles
        #void CreateFields(HWND hParent, HFONT hFont)
        #void AddButton(HWND hParent, HFONT hFont, const wchar_t* text, int id, int x, int y)
        +Panel(const wstring& panelTitle, const vector~wstring~& fields)
        +virtual ~Panel()
        +void Show(HWND hParent, HFONT hFont)
        +void Hide()
        +void SaveValues()
        +const wstring& GetTitle() const
        +const vector~wstring~& GetFieldNames() const
        +const vector~wstring~& GetValues() const
        +virtual void CreateNavButtons(HWND hParent, HFONT hFont)*
    }

    class FirstPanel {
        +FirstPanel(const wstring& panelTitle, const vector~wstring~& fields)
        +void CreateNavButtons(HWND hParent, HFONT hFont)
    }

    class MiddlePanel {
        +MiddlePanel(const wstring& panelTitle, const vector~wstring~& fields)
        +void CreateNavButtons(HWND hParent, HFONT hFont)
    }

    class LastPanel {
        +LastPanel(const wstring& panelTitle, const vector~wstring~& fields)
        +void CreateNavButtons(HWND hParent, HFONT hFont)
    }

    class RegWizard {
        -HWND hMainWnd
        -HWND hWizardWnd
        -HFONT hRegularFont
        -HFONT hBoldFont
        -vector~Panel*~ panels
        -int currentIndex
        -wstring configPath
        -wstring resultPath
        -wstring resultText
        -int scrollY
        -void ClearPanels()
        -bool LoadConfig(const wstring& filePath, wstring& errorMsg)
        -void ShowCurrentPanel()
        -void SaveResultToFile()
        -void LoadResultFromFile()
        -void CloseWizard()
        -static wstring ResolveDefaultFile(const wchar_t* fileName)
        -static wstring Utf8ToWide(const string& str)
        -static string WideToUtf8(const wstring& wstr)
        -static wstring Trim(const wstring& s)
        -static LRESULT WizardWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
        +RegWizard()
        +~RegWizard()
        +void Init(HWND mainHwnd)
        +void SetConfigPath(const wstring& path)
        +const wstring& GetConfigPath() const
        +HWND GetWizardHwnd() const
        +void Start()
        +void Next()
        +void Back()
        +void Finish()
        +void Cancel()
        +void PaintMain(HDC hdc, RECT rc)
        +void OnMainScroll(WPARAM wParam)
        +void OnMainWheel(short delta)
    }

    class PanelSpec {
        <<struct>>
        +wstring title
        +vector~wstring~ fields
    }

    class MainModule {
        <<main.cpp>>
        +RegWizard g_wizard
        +void BuildMenu(HWND hWnd)
        +void ChooseConfigFile(HWND hWnd)
        +LRESULT MainWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
        +int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
    }

    Panel <|-- FirstPanel : успадковує
    Panel <|-- MiddlePanel : успадковує
    Panel <|-- LastPanel : успадковує

    MainModule *-- RegWizard : g_wizard
    RegWizard *-- Panel : panels (3..10)
    RegWizard ..> FirstPanel : створює
    RegWizard ..> MiddlePanel : створює
    RegWizard ..> LastPanel : створює
    RegWizard ..> PanelSpec : парсить конфіг
```