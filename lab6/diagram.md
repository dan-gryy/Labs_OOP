## Лабораторна робота №6 (Варіант 8 / Модуль 0)

```mermaid
sequenceDiagram
    actor User as Користувач
    participant Lab6 as Lab6.exe (Менеджер)
    participant Obj2 as Object2.exe (Генератор)
    participant Clip as Буфер обміну Windows
    participant Obj3 as Object3.exe (Графік)

    User->>Lab6: Вибір меню "Ввести параметри..." (IDM_START)
    Lab6-->>User: Відкриття діалогу IDD_INPUT
    User->>Lab6: Введення nPoint, xMin, xMax, yMin, yMax і натискання "Виконати" (IDOK)

    alt Object2.exe ще не запущений
        Lab6->>Obj2: CreateProcessW("Object2.exe")
        activate Obj2
    end

    Lab6->>Obj2: SendMessageW(WM_COPYDATA, TaskData)
    Lab6->>Obj2: PostMessageW(APP_START_GEN)

    Obj2->>Obj2: Генерація nPoint точок (x, y)
    Obj2->>Clip: OpenClipboard() -> SetClipboardData(CF_UNICODETEXT)
    Obj2->>Obj2: InvalidateRect() (вивід списку точок у вікні)
    Obj2-->>Lab6: PostMessageW(APP_DONE_GEN)

    alt Object3.exe ще не запущений
        Lab6->>Obj3: CreateProcessW("Object3.exe")
        activate Obj3
    end

    Lab6->>Obj3: PostMessageW(APP_DRAW_GRAPH)
    Lab6->>Lab6: PlaceWindows() (розміщення 3 вікон на екрані)

    Obj3->>Clip: OpenClipboard() -> GetClipboardData(CF_UNICODETEXT)
    Clip-->>Obj3: Текстові координати (x, y)
    Obj3->>Obj3: Сортування за X та побудова графіка y = f(x)

    opt Закриття головного менеджера (WM_DESTROY)
        User->>Lab6: Закриття вікна Lab6
        Lab6->>Obj2: PostMessageW(WM_CLOSE)
        deactivate Obj2
        Lab6->>Obj3: PostMessageW(WM_CLOSE)
        deactivate Obj3
    end
```