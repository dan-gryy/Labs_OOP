#pragma once
#include "panel.h"

class FirstPanel : public Panel {
public:
    FirstPanel(const std::wstring& panelTitle, const std::vector<std::wstring>& fields);
    void CreateNavButtons(HWND hParent, HFONT hFont) override;
};

class MiddlePanel : public Panel {
public:
    MiddlePanel(const std::wstring& panelTitle, const std::vector<std::wstring>& fields);
    void CreateNavButtons(HWND hParent, HFONT hFont) override;
};

class LastPanel : public Panel {
public:
    LastPanel(const std::wstring& panelTitle, const std::vector<std::wstring>& fields);
    void CreateNavButtons(HWND hParent, HFONT hFont) override;
};
