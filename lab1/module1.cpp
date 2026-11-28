#include "module1.h"
#include "resource.h"

// Функція локальна для цього модуля, невидима зовні
static INT_PTR CALLBACK DlgProc1(HWND hwndDlg, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
    case WM_INITDIALOG:
        // Зберігаємо вказівник на рядок, куди запишемо результат
        SetWindowLongPtr(hwndDlg, GWLP_USERDATA, (LONG_PTR)lParam);
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK) {
            std::wstring* pResult = (std::wstring*)GetWindowLongPtr(hwndDlg, GWLP_USERDATA);
            wchar_t buffer[256];
            GetDlgItemTextW(hwndDlg, IDC_EDIT_TEXT, buffer, 256);
            if (pResult) {
                *pResult = buffer;
            }
            EndDialog(hwndDlg, 1);
            return (INT_PTR)TRUE;
        }
        else if (LOWORD(wParam) == IDCANCEL) {
            EndDialog(hwndDlg, 0);
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}

std::wstring RunModule1(HWND hParent) {
    std::wstring resultText = L"";
    DialogBoxParamW(GetModuleHandle(NULL), MAKEINTRESOURCEW(IDD_DIALOG1), hParent, DlgProc1, (LPARAM)&resultText);
    return resultText;
}