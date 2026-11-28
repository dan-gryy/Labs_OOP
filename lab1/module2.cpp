#include "module2.h"
#include "resource.h"

struct ScrollData {
    std::wstring* resultText;
    int currentValue;
};

// Callback-функція прихована
static INT_PTR CALLBACK DlgProc2(HWND hwndDlg, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    ScrollData* pData = (ScrollData*)GetWindowLongPtr(hwndDlg, GWLP_USERDATA);

    switch (uMsg) {
    case WM_INITDIALOG: {
        pData = (ScrollData*)lParam;
        SetWindowLongPtr(hwndDlg, GWLP_USERDATA, (LONG_PTR)pData);
        pData->currentValue = 1; // Початкове значення
        
        SetScrollRange(GetDlgItem(hwndDlg, IDC_SCROLLBAR), SB_CTL, 1, 100, TRUE);
        SetScrollPos(GetDlgItem(hwndDlg, IDC_SCROLLBAR), SB_CTL, 1, TRUE);
        SetDlgItemTextW(hwndDlg, IDC_SCROLL_VAL, L"1");
        return (INT_PTR)TRUE;
    }
    case WM_HSCROLL: {
        if (!pData) break;
        int scrollPos = pData->currentValue;
        int scrollCode = LOWORD(wParam);

        switch (scrollCode) {
            case SB_LINELEFT: scrollPos -= 1; break;
            case SB_LINERIGHT: scrollPos += 1; break;
            case SB_PAGELEFT: scrollPos -= 10; break;
            case SB_PAGERIGHT: scrollPos += 10; break;
            case SB_THUMBPOSITION:
            case SB_THUMBTRACK: scrollPos = HIWORD(wParam); break;
        }

        if (scrollPos < 1) scrollPos = 1;
        if (scrollPos > 100) scrollPos = 100;

        pData->currentValue = scrollPos;
        SetScrollPos(GetDlgItem(hwndDlg, IDC_SCROLLBAR), SB_CTL, scrollPos, TRUE);
        SetDlgItemTextW(hwndDlg, IDC_SCROLL_VAL, std::to_wstring(scrollPos).c_str());
        return (INT_PTR)TRUE;
    }
    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK) {
            if (pData && pData->resultText) {
                *(pData->resultText) = std::to_wstring(pData->currentValue);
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

std::wstring RunModule2(HWND hParent) {
    std::wstring resultText = L"";
    ScrollData data = { &resultText, 1 };
    DialogBoxParamW(GetModuleHandle(NULL), MAKEINTRESOURCEW(IDD_DIALOG2), hParent, DlgProc2, (LPARAM)&data);
    return resultText;
}