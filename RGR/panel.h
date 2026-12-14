#pragma once
#include <windows.h>
#include <string>
#include <vector>

#define ID_BTN_NEXT   201
#define ID_BTN_BACK   202
#define ID_BTN_FINISH 203
#define ID_BTN_CANCEL 204

class Panel {
protected:
    std::wstring title;
    std::vector<std::wstring> fieldNames;
    std::vector<std::wstring> values;
    std::vector<HWND> editHandles;
    std::vector<HWND> allHandles;

    void CreateFields(HWND hParent, HFONT hFont);
    void AddButton(HWND hParent, HFONT hFont, const wchar_t* text, int id, int x, int y);

public:
    Panel(const std::wstring& panelTitle, const std::vector<std::wstring>& fields);
    virtual ~Panel();

    void Show(HWND hParent, HFONT hFont);
    void Hide();
    void SaveValues();

    const std::wstring& GetTitle() const { return title; }
    const std::vector<std::wstring>& GetFieldNames() const { return fieldNames; }
    const std::vector<std::wstring>& GetValues() const { return values; }

    virtual void CreateNavButtons(HWND hParent, HFONT hFont) = 0;
};
