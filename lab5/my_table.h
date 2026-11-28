#pragma once
#include <windows.h>
#include <commctrl.h>
#include <functional>

class MyTable {
private:
    HWND hWndTable;
    HWND hWndListView;
    HWND hWndParent;
    std::function<void(int)> onSelectCallback;
    std::function<void(int)> onDeleteCallback;

    static LRESULT CALLBACK TableWndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

public:
    MyTable();
    ~MyTable();

    void Create(HWND parent);
    void Toggle();
    void Close();
    bool IsVisible() const;

    void AddRow(const wchar_t* name, long x1, long y1, long x2, long y2);
    void RemoveRow(int index);
    void Clear();

    void SetOnSelect(std::function<void(int)> cb) { onSelectCallback = cb; }
    void SetOnDelete(std::function<void(int)> cb) { onDeleteCallback = cb; }
};