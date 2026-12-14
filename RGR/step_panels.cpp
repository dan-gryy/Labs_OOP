#include "step_panels.h"

FirstPanel::FirstPanel(const std::wstring& panelTitle, const std::vector<std::wstring>& fields)
    : Panel(panelTitle, fields) {
}

void FirstPanel::CreateNavButtons(HWND hParent, HFONT hFont) {
    AddButton(hParent, hFont, L"Далі >>", ID_BTN_NEXT, 210, 338);
    AddButton(hParent, hFont, L"Відміна", ID_BTN_CANCEL, 325, 338);
}

MiddlePanel::MiddlePanel(const std::wstring& panelTitle, const std::vector<std::wstring>& fields)
    : Panel(panelTitle, fields) {
}

void MiddlePanel::CreateNavButtons(HWND hParent, HFONT hFont) {
    AddButton(hParent, hFont, L"<< Назад", ID_BTN_BACK, 95, 338);
    AddButton(hParent, hFont, L"Далі >>", ID_BTN_NEXT, 210, 338);
    AddButton(hParent, hFont, L"Відміна", ID_BTN_CANCEL, 325, 338);
}

LastPanel::LastPanel(const std::wstring& panelTitle, const std::vector<std::wstring>& fields)
    : Panel(panelTitle, fields) {
}

void LastPanel::CreateNavButtons(HWND hParent, HFONT hFont) {
    AddButton(hParent, hFont, L"<< Назад", ID_BTN_BACK, 95, 338);
    AddButton(hParent, hFont, L"Завершити", ID_BTN_FINISH, 210, 338);
    AddButton(hParent, hFont, L"Відміна", ID_BTN_CANCEL, 325, 338);
}
