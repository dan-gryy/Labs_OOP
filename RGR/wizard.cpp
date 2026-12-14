#include "wizard.h"
#include "step_panels.h"
#include <fstream>
#include <sstream>
#include <cstdio>

struct PanelSpec {
    std::wstring title;
    std::vector<std::wstring> fields;
};

RegWizard::RegWizard() {
    hMainWnd = NULL;
    hWizardWnd = NULL;
    hRegularFont = NULL;
    hBoldFont = NULL;
    currentIndex = 0;
    scrollY = 0;
}

RegWizard::~RegWizard() {
    CloseWizard();
    if (hRegularFont) DeleteObject(hRegularFont);
    if (hBoldFont) DeleteObject(hBoldFont);
}

std::wstring RegWizard::ResolveDefaultFile(const wchar_t* fileName) {
    DWORD attr = GetFileAttributesW(fileName);
    if (attr != INVALID_FILE_ATTRIBUTES) {
        return fileName;
    }
    wchar_t exePath[MAX_PATH];
    GetModuleFileNameW(NULL, exePath, MAX_PATH);
    wchar_t* slash = wcsrchr(exePath, L'\\');
    if (slash) {
        *(slash + 1) = L'\0';
        std::wstring full = std::wstring(exePath) + fileName;
        return full;
    }
    return fileName;
}

void RegWizard::Init(HWND mainHwnd) {
    hMainWnd = mainHwnd;

    hRegularFont = CreateFontW(
        -15, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI"
    );

    hBoldFont = CreateFontW(
        -17, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI"
    );

    WNDCLASSEXW wcex = { 0 };
    wcex.cbSize = sizeof(WNDCLASSEXW);
    wcex.lpfnWndProc = WizardWndProc;
    wcex.hInstance = GetModuleHandleW(NULL);
    wcex.hCursor = LoadCursorW(NULL, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszClassName = L"RegWizardWndClass";
    RegisterClassExW(&wcex);

    configPath = ResolveDefaultFile(L"config.txt");
    resultPath = ResolveDefaultFile(L"result.txt");

    LoadResultFromFile();
    if (resultText.empty()) {
        resultText = L"Файл результатів реєстрації ще не сформовано.\r\n"
                     L"Поточна конфігурація: " + configPath + L"\r\n\r\n"
                     L"Оберіть у меню: Реєстрація -> Почати реєстрацію.";
    }
}

void RegWizard::SetConfigPath(const std::wstring& path) {
    configPath = path;
    size_t pos = configPath.find_last_of(L"\\/");
    if (pos != std::wstring::npos) {
        resultPath = configPath.substr(0, pos + 1) + L"result.txt";
    } else {
        resultPath = L"result.txt";
    }
    if (GetFileAttributesW(resultPath.c_str()) == INVALID_FILE_ATTRIBUTES) {
        resultText = L"Обрано новий файл конфігурації:\r\n" + configPath +
                     L"\r\n\r\nНатисніть: Реєстрація -> Почати реєстрацію.";
    }
    InvalidateRect(hMainWnd, NULL, TRUE);
}

void RegWizard::ClearPanels() {
    for (size_t i = 0; i < panels.size(); i++) {
        delete panels[i];
    }
    panels.clear();
    currentIndex = 0;
}

std::wstring RegWizard::Utf8ToWide(const std::string& str) {
    if (str.empty()) return L"";
    int sizeNeeded = MultiByteToWideChar(CP_UTF8, 0, str.c_str(), (int)str.size(), NULL, 0);
    std::wstring res(sizeNeeded, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, str.c_str(), (int)str.size(), &res[0], sizeNeeded);
    return res;
}

std::string RegWizard::WideToUtf8(const std::wstring& wstr) {
    if (wstr.empty()) return "";
    int sizeNeeded = WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), (int)wstr.size(), NULL, 0, NULL, NULL);
    std::string res(sizeNeeded, '\0');
    WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), (int)wstr.size(), &res[0], sizeNeeded, NULL, NULL);
    return res;
}

std::wstring RegWizard::Trim(const std::wstring& s) {
    size_t start = 0;
    while (start < s.size() && (s[start] == L' ' || s[start] == L'\t' || s[start] == L'\r' || s[start] == L'\n')) {
        start++;
    }
    size_t end = s.size();
    while (end > start && (s[end - 1] == L' ' || s[end - 1] == L'\t' || s[end - 1] == L'\r' || s[end - 1] == L'\n')) {
        end--;
    }
    return s.substr(start, end - start);
}

bool RegWizard::LoadConfig(const std::wstring& filePath, std::wstring& errorMsg) {
    ClearPanels();

    std::string narrowPath = WideToUtf8(filePath);
    std::ifstream file(narrowPath.c_str(), std::ios::binary);
    if (!file.is_open()) {
        errorMsg = L"Не вдалося відкрити файл конфігурації:\n" + filePath;
        return false;
    }

    std::ostringstream ss;
    ss << file.rdbuf();
    std::string raw = ss.str();
    file.close();

    if (raw.size() >= 3 &&
        (unsigned char)raw[0] == 0xEF &&
        (unsigned char)raw[1] == 0xBB &&
        (unsigned char)raw[2] == 0xBF) {
        raw.erase(0, 3);
    }

    std::wstring content = Utf8ToWide(raw);
    std::wistringstream lines(content);
    std::wstring line;

    std::vector<PanelSpec> specs;
    while (std::getline(lines, line)) {
        std::wstring trimmed = Trim(line);
        if (trimmed.empty() || trimmed[0] == L'#' || trimmed[0] == L';') {
            continue;
        }

        if (trimmed.front() == L'[' && trimmed.back() == L']' && trimmed.size() > 2) {
            PanelSpec spec;
            spec.title = Trim(trimmed.substr(1, trimmed.size() - 2));
            specs.push_back(spec);
        } else {
            if (specs.empty()) {
                errorMsg = L"Помилка формату конфігурації: поле вказано до заголовка панелі [Назва].";
                return false;
            }
            specs.back().fields.push_back(trimmed);
        }
    }

    if (specs.size() < 3 || specs.size() > 10) {
        errorMsg = L"Кількість панелей у файлі конфігурації має бути від 3 до 10 (знайдено: " +
                   std::to_wstring(specs.size()) + L").";
        return false;
    }

    for (size_t i = 0; i < specs.size(); i++) {
        if (specs[i].fields.size() < 1 || specs[i].fields.size() > 5) {
            errorMsg = L"Панель «" + specs[i].title +
                       L"» має містити від 1 до 5 полів вводу (знайдено: " +
                       std::to_wstring(specs[i].fields.size()) + L").";
            return false;
        }
    }

    for (size_t i = 0; i < specs.size(); i++) {
        if (i == 0) {
            panels.push_back(new FirstPanel(specs[i].title, specs[i].fields));
        } else if (i + 1 == specs.size()) {
            panels.push_back(new LastPanel(specs[i].title, specs[i].fields));
        } else {
            panels.push_back(new MiddlePanel(specs[i].title, specs[i].fields));
        }
    }

    return true;
}

void RegWizard::Start() {
    if (hWizardWnd) {
        SetForegroundWindow(hWizardWnd);
        return;
    }

    std::wstring errorMsg;
    if (!LoadConfig(configPath, errorMsg)) {
        MessageBoxW(hMainWnd, errorMsg.c_str(), L"Помилка конфігурації", MB_OK | MB_ICONERROR);
        return;
    }

    RECT rcMain;
    GetWindowRect(hMainWnd, &rcMain);
    int winW = 465;
    int winH = 415;
    int posX = rcMain.left + ((rcMain.right - rcMain.left) - winW) / 2;
    int posY = rcMain.top + ((rcMain.bottom - rcMain.top) - winH) / 2;

    hWizardWnd = CreateWindowExW(
        0, L"RegWizardWndClass", L"Реєстрація користувача",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU,
        posX, posY, winW, winH,
        hMainWnd, NULL, GetModuleHandleW(NULL), this
    );

    EnableWindow(hMainWnd, FALSE);
    ShowWindow(hWizardWnd, SW_SHOW);
    UpdateWindow(hWizardWnd);

    currentIndex = 0;
    ShowCurrentPanel();
}

void RegWizard::ShowCurrentPanel() {
    if (currentIndex >= 0 && currentIndex < (int)panels.size()) {
        panels[currentIndex]->Show(hWizardWnd, hRegularFont);
        InvalidateRect(hWizardWnd, NULL, TRUE);
    }
}

void RegWizard::Next() {
    if (currentIndex + 1 < (int)panels.size()) {
        panels[currentIndex]->Hide();
        currentIndex++;
        ShowCurrentPanel();
    }
}

void RegWizard::Back() {
    if (currentIndex > 0) {
        panels[currentIndex]->Hide();
        currentIndex--;
        ShowCurrentPanel();
    }
}

void RegWizard::Finish() {
    if (currentIndex >= 0 && currentIndex < (int)panels.size()) {
        panels[currentIndex]->SaveValues();
    }
    SaveResultToFile();
    CloseWizard();
    LoadResultFromFile();
    scrollY = 0;
    InvalidateRect(hMainWnd, NULL, TRUE);
}

void RegWizard::Cancel() {
    CloseWizard();
}

void RegWizard::CloseWizard() {
    ClearPanels();
    if (hWizardWnd) {
        HWND hwndToClose = hWizardWnd;
        hWizardWnd = NULL;
        EnableWindow(hMainWnd, TRUE);
        DestroyWindow(hwndToClose);
        SetForegroundWindow(hMainWnd);
    }
}

void RegWizard::SaveResultToFile() {
    std::wostringstream out;
    out << L"=== Результат реєстрації ===\r\n";
    out << L"Файл конфігурації: " << configPath << L"\r\n\r\n";

    for (size_t i = 0; i < panels.size(); i++) {
        out << (i + 1) << L". " << panels[i]->GetTitle() << L"\r\n";
        const std::vector<std::wstring>& names = panels[i]->GetFieldNames();
        const std::vector<std::wstring>& vals = panels[i]->GetValues();
        for (size_t j = 0; j < names.size(); j++) {
            out << L"   " << names[j] << L": " << vals[j] << L"\r\n";
        }
        out << L"\r\n";
    }

    std::string utf8 = WideToUtf8(out.str());
    std::string narrowPath = WideToUtf8(resultPath);
    std::ofstream file(narrowPath.c_str(), std::ios::binary);
    if (file.is_open()) {
        const unsigned char bom[3] = { 0xEF, 0xBB, 0xBF };
        file.write((const char*)bom, 3);
        file.write(utf8.c_str(), utf8.size());
        file.close();
    }
}

void RegWizard::LoadResultFromFile() {
    std::string narrowPath = WideToUtf8(resultPath);
    std::ifstream file(narrowPath.c_str(), std::ios::binary);
    if (!file.is_open()) {
        resultText.clear();
        return;
    }

    std::ostringstream ss;
    ss << file.rdbuf();
    std::string raw = ss.str();
    file.close();

    if (raw.size() >= 3 &&
        (unsigned char)raw[0] == 0xEF &&
        (unsigned char)raw[1] == 0xBB &&
        (unsigned char)raw[2] == 0xBF) {
        raw.erase(0, 3);
    }

    resultText = Utf8ToWide(raw);
}

void RegWizard::PaintMain(HDC hdc, RECT rc) {
    HFONT oldFont = (HFONT)SelectObject(hdc, hRegularFont);
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, RGB(25, 25, 25));

    RECT drawRc = { 20, 16 - scrollY, rc.right - 20, rc.bottom + 2000 };
    DrawTextW(hdc, resultText.c_str(), -1, &drawRc, DT_LEFT | DT_TOP | DT_WORDBREAK | DT_NOPREFIX);

    SelectObject(hdc, oldFont);
}

void RegWizard::OnMainScroll(WPARAM wParam) {
    int action = LOWORD(wParam);
    if (action == SB_LINEUP) scrollY -= 24;
    else if (action == SB_LINEDOWN) scrollY += 24;
    else if (action == SB_PAGEUP) scrollY -= 120;
    else if (action == SB_PAGEDOWN) scrollY += 120;
    else if (action == SB_THUMBTRACK) scrollY = HIWORD(wParam);

    if (scrollY < 0) scrollY = 0;
    SetScrollPos(hMainWnd, SB_VERT, scrollY, TRUE);
    InvalidateRect(hMainWnd, NULL, TRUE);
}

void RegWizard::OnMainWheel(short delta) {
    scrollY -= (delta / WHEEL_DELTA) * 40;
    if (scrollY < 0) scrollY = 0;
    SetScrollPos(hMainWnd, SB_VERT, scrollY, TRUE);
    InvalidateRect(hMainWnd, NULL, TRUE);
}

LRESULT CALLBACK RegWizard::WizardWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    RegWizard* pWiz = (RegWizard*)GetWindowLongPtrW(hWnd, GWLP_USERDATA);

    switch (msg) {
    case WM_CREATE: {
        LPCREATESTRUCTW pcs = (LPCREATESTRUCTW)lParam;
        SetWindowLongPtrW(hWnd, GWLP_USERDATA, (LONG_PTR)pcs->lpCreateParams);
        break;
    }

    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        if (pWiz && pWiz->currentIndex >= 0 && pWiz->currentIndex < (int)pWiz->panels.size()) {
            SetBkMode(hdc, TRANSPARENT);

            wchar_t stepInfo[64];
            swprintf(stepInfo, 64, L"Крок %d з %d", pWiz->currentIndex + 1, (int)pWiz->panels.size());

            HFONT oldFont = (HFONT)SelectObject(hdc, pWiz->hRegularFont);
            SetTextColor(hdc, RGB(95, 105, 120));
            TextOutW(hdc, 25, 10, stepInfo, (int)wcslen(stepInfo));

            SelectObject(hdc, pWiz->hBoldFont);
            SetTextColor(hdc, RGB(20, 20, 20));
            const std::wstring& title = pWiz->panels[pWiz->currentIndex]->GetTitle();
            TextOutW(hdc, 25, 30, title.c_str(), (int)title.size());

            HPEN hPen = CreatePen(PS_SOLID, 1, RGB(215, 215, 215));
            HPEN oldPen = (HPEN)SelectObject(hdc, hPen);
            MoveToEx(hdc, 20, 324, NULL);
            LineTo(hdc, 435, 324);

            SelectObject(hdc, oldPen);
            DeleteObject(hPen);
            SelectObject(hdc, oldFont);
        }
        EndPaint(hWnd, &ps);
        break;
    }

    case WM_COMMAND:
        if (pWiz) {
            switch (LOWORD(wParam)) {
            case ID_BTN_NEXT:   pWiz->Next(); break;
            case ID_BTN_BACK:   pWiz->Back(); break;
            case ID_BTN_FINISH: pWiz->Finish(); break;
            case ID_BTN_CANCEL: pWiz->Cancel(); break;
            }
        }
        break;

    case WM_CLOSE:
        if (pWiz) {
            pWiz->Cancel();
        }
        return 0;

    default:
        return DefWindowProcW(hWnd, msg, wParam, lParam);
    }
    return 0;
}
