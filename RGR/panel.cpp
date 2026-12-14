#include "panel.h"

Panel::Panel(const std::wstring& panelTitle, const std::vector<std::wstring>& fields)
    : title(panelTitle), fieldNames(fields) {
    values.resize(fieldNames.size(), L"");
}

Panel::~Panel() {
    Hide();
}

void Panel::CreateFields(HWND hParent, HFONT hFont) {
    for (size_t i = 0; i < fieldNames.size(); i++) {
        int y = 62 + (int)i * 50;
        std::wstring labelText = fieldNames[i] + L":";

        HWND hLabel = CreateWindowW(
            L"STATIC", labelText.c_str(),
            WS_CHILD | WS_VISIBLE,
            25, y, 405, 18,
            hParent, NULL, GetModuleHandleW(NULL), NULL
        );
        SendMessageW(hLabel, WM_SETFONT, (WPARAM)hFont, TRUE);
        allHandles.push_back(hLabel);

        HWND hEdit = CreateWindowExW(
            WS_EX_CLIENTEDGE, L"EDIT", values[i].c_str(),
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL,
            25, y + 20, 405, 24,
            hParent, NULL, GetModuleHandleW(NULL), NULL
        );
        SendMessageW(hEdit, WM_SETFONT, (WPARAM)hFont, TRUE);
        editHandles.push_back(hEdit);
        allHandles.push_back(hEdit);
    }

    if (!editHandles.empty()) {
        SetFocus(editHandles[0]);
    }
}

void Panel::AddButton(HWND hParent, HFONT hFont, const wchar_t* text, int id, int x, int y) {
    HWND hBtn = CreateWindowW(
        L"BUTTON", text,
        WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
        x, y, 105, 28,
        hParent, (HMENU)(INT_PTR)id, GetModuleHandleW(NULL), NULL
    );
    SendMessageW(hBtn, WM_SETFONT, (WPARAM)hFont, TRUE);
    allHandles.push_back(hBtn);
}

void Panel::Show(HWND hParent, HFONT hFont) {
    Hide();
    CreateFields(hParent, hFont);
    CreateNavButtons(hParent, hFont);
}

void Panel::SaveValues() {
    for (size_t i = 0; i < editHandles.size(); i++) {
        if (IsWindow(editHandles[i])) {
            int len = GetWindowTextLengthW(editHandles[i]);
            std::wstring text(len + 1, L'\0');
            GetWindowTextW(editHandles[i], &text[0], len + 1);
            text.resize(len);
            values[i] = text;
        }
    }
}

void Panel::Hide() {
    if (!editHandles.empty()) {
        SaveValues();
    }
    for (size_t i = 0; i < allHandles.size(); i++) {
        if (IsWindow(allHandles[i])) {
            DestroyWindow(allHandles[i]);
        }
    }
    editHandles.clear();
    allHandles.clear();
}
