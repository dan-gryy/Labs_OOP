#pragma once
#include <windows.h>
#include <string>
#include <vector>
#include "panel.h"

class RegWizard {
private:
    HWND hMainWnd;
    HWND hWizardWnd;
    HFONT hRegularFont;
    HFONT hBoldFont;
    std::vector<Panel*> panels;
    int currentIndex;
    std::wstring configPath;
    std::wstring resultPath;
    std::wstring resultText;
    int scrollY;

    void ClearPanels();
    bool LoadConfig(const std::wstring& filePath, std::wstring& errorMsg);
    void ShowCurrentPanel();
    void SaveResultToFile();
    void LoadResultFromFile();
    void CloseWizard();

    static std::wstring ResolveDefaultFile(const wchar_t* fileName);
    static std::wstring Utf8ToWide(const std::string& str);
    static std::string WideToUtf8(const std::wstring& wstr);
    static std::wstring Trim(const std::wstring& s);
    static LRESULT CALLBACK WizardWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

public:
    RegWizard();
    ~RegWizard();

    void Init(HWND mainHwnd);
    void SetConfigPath(const std::wstring& path);
    const std::wstring& GetConfigPath() const { return configPath; }
    HWND GetWizardHwnd() const { return hWizardWnd; }

    void Start();
    void Next();
    void Back();
    void Finish();
    void Cancel();

    void PaintMain(HDC hdc, RECT rc);
    void OnMainScroll(WPARAM wParam);
    void OnMainWheel(short delta);
};
