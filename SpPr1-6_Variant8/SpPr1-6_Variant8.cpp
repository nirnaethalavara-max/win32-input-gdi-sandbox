// SpPr1-6_Variant8.cpp : Определяет точку входа для приложения.
//

#include "framework.h"
#include "SpPr1-6_Variant8.h"
#include <windowsx.h>

#define MAX_LOADSTRING 100

// Глобальные переменные:
HINSTANCE hInst;                                // текущий экземпляр
WCHAR szTitle[MAX_LOADSTRING];                  // Текст строки заголовка
WCHAR szWindowClass[MAX_LOADSTRING];            // имя класса главного окна

HWND hFrame;             // Хэндл акна-рамкі
int xPos = 80, yPos = 180; // Бягучыя каардынаты
int cxFrame = 200, cyFrame = 200; // Памеры
int step = 8;           // Крок d
COLORREF cfColor = RGB(255, 0, 0); // Колер тэксту (чырвоны)

BOOL isDrawingMode = FALSE; // Ці ўключаны рэжым F2
BOOL isTracking = FALSE;    // Ці малюем мы ў гэты канкрэтны момант
POINT lastPoint;            // Апошняя кропка, дзе была мыш

int nStep = 10;           // Кожнае 10-е паведамленне
int markerSize = 10;      // Памер трохвугольніка
// Колер CF: 0,5 чырвонага (128) + 1.0 сіняга (255) = фіялетавы
COLORREF CF = RGB(128, 0, 255);



// Отправить объявления функций, включенных в этот модуль кода:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);
BOOL km_OnCreate(HWND hwnd, LPCREATESTRUCT lpCreateStruct);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                     _In_opt_ HINSTANCE hPrevInstance,
                     _In_ LPWSTR    lpCmdLine,
                     _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    // TODO: Разместите код здесь.

    // Инициализация глобальных строк
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_SPPR16VARIANT8, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    // Выполнить инициализацию приложения:
    if (!InitInstance (hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_SPPR16VARIANT8));

    MSG msg;

    // Цикл основного сообщения:
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    return (int) msg.wParam;
}



//
//  ФУНКЦИЯ: MyRegisterClass()
//
//  ЦЕЛЬ: Регистрирует класс окна.
//
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc    = WndProc;
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_SPPR16VARIANT8));
    wcex.hCursor        = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW+1);
    wcex.lpszMenuName   = MAKEINTRESOURCEW(IDC_SPPR16VARIANT8);
    wcex.lpszClassName  = szWindowClass;
    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

//
//   ФУНКЦИЯ: InitInstance(HINSTANCE, int)
//
//   ЦЕЛЬ: Сохраняет маркер экземпляра и создает главное окно
//
//   КОММЕНТАРИИ:
//
//        В этой функции маркер экземпляра сохраняется в глобальной переменной, а также
//        создается и выводится главное окно программы.
//
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
   hInst = hInstance; // Сохранить маркер экземпляра в глобальной переменной

   HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
      CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, hInstance, nullptr);

   if (!hWnd)
   {
      return FALSE;
   }

   ShowWindow(hWnd, nCmdShow);
   UpdateWindow(hWnd);

   return TRUE;
}

//
//  ФУНКЦИЯ: WndProc(HWND, UINT, WPARAM, LPARAM)
//
//  ЦЕЛЬ: Обрабатывает сообщения в главном окне.
//
//  WM_COMMAND  - обработать меню приложения
//  WM_PAINT    - Отрисовка главного окна
//  WM_DESTROY  - отправить сообщение о выходе и вернуться
//
//
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
   
    switch (message)
    {
    case WM_CREATE:
        return km_OnCreate(hWnd, (CREATESTRUCT*)lParam);

    case WM_COMMAND:
        {
            int wmId = LOWORD(wParam);
            // Разобрать выбор в меню:
            switch (wmId)
            {
            case IDM_ABOUT:
                DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
                break;
            case IDM_EXIT:
                DestroyWindow(hWnd);
                break;
            default:
                return DefWindowProc(hWnd, message, wParam, lParam);
            }
        }
        break;

    case WM_KEYDOWN: // Апрацоўка націску клавіш
        switch (wParam)
        {
        case VK_F2: // Пункт 3: Уключыць рэжым
            isDrawingMode = TRUE;
            SetWindowText(hWnd, L"Рэжым малявання: УКЛЮЧАНЫ");
            break;

        case VK_F3: // Пункт 4: Выключыць рэжым
            isDrawingMode = FALSE;
            isTracking = FALSE; // Скідваем след, каб не было "скачка" пры наступным уключэнні
            SetWindowText(hWnd, L"Рэжым малявання: ВЫКЛЮЧАНЫ");
            break;
        case 'Z':  xPos -= step; break; // К1
        case 'X': xPos += step; break; // К2
        case 'C':    yPos -= step; break; // К3
        case 'V':  yPos += step; break; // К4
        }
        // Рухаем акно-рамку
        MoveWindow(hFrame, xPos, yPos, cxFrame, cyFrame, TRUE);
        // Перамалёўваем галоўнае акно, каб абнавіць тэкст каардынат
        InvalidateRect(hWnd, NULL, TRUE);
        break;

    case WM_MOUSEMOVE:
        if (isDrawingMode) {
            int xMouse = GET_X_LPARAM(lParam);
            int yMouse = GET_Y_LPARAM(lParam);

            HDC hdc = GetDC(hWnd); 
            HPEN hPen = CreatePen(PS_SOLID, 2, CF); // Фіялетавы след таўшчынёй 2
            SelectObject(hdc, hPen);

            if (isTracking) {
                // Малюем лінію ад мінулай кропкі да бягучай
                MoveToEx(hdc, lastPoint.x, lastPoint.y, NULL);
                LineTo(hdc, xMouse, yMouse);
            }

            // Захоўваем бягучыя каардынаты як "апошнія" для наступнага кроку
            lastPoint.x = xMouse;
            lastPoint.y = yMouse;
            isTracking = TRUE;

            DeleteObject(hPen);
            ReleaseDC(hWnd, hdc); 

            if (isDrawingMode && (wParam & MK_LBUTTON))
            {
                static int msgCounter = 0; // Статычны лічыльнік
                msgCounter++;

                if (msgCounter >= nStep)
                {
                    int x = GET_X_LPARAM(lParam);
                    int y = GET_Y_LPARAM(lParam);

                    // Правяраем, ці знаходзіцца мыш у межах рамкі
                    if (x >= xPos && x <= (xPos + cxFrame) &&
                        y >= yPos && y <= (yPos + cyFrame))
                    {
                        HDC hdc = GetDC(hWnd);

                        // Ствараем пензаль і аловак колеру CF
                        HBRUSH hBrush = CreateSolidBrush(cfColor);
                        HPEN hPen = CreatePen(PS_SOLID, 1, cfColor);
                        SelectObject(hdc, hBrush);
                        SelectObject(hdc, hPen);

                        // Вызначаем 3 кропкі для трохвугольніка (маркер F)
                        POINT vertices[3];
                        vertices[0].x = x;                      // Верхняя вяршыня
                        vertices[0].y = y - markerSize;
                        vertices[1].x = x - markerSize;         // Левы кут
                        vertices[1].y = y + markerSize;
                        vertices[2].x = x + markerSize;         // Правы кут
                        vertices[2].y = y + markerSize;

                        // Малюем фігуру
                        Polygon(hdc, vertices, 3);

                        // Вызваляем рэсурсы
                        DeleteObject(hBrush);
                        DeleteObject(hPen);
                        ReleaseDC(hWnd, hdc);
                    }
                    msgCounter = 0; // Скідваем лічыльнік
                }

            }

        }
        else {
            isTracking = FALSE; // Скідваем след, калі рэжым выключаны
        }
        break;

    case WM_PAINT:
        {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hWnd, &ps);
            RECT rect;
            GetClientRect(hWnd, &rect); // Атрымліваем памер галоўнага акна

            TCHAR buffer[50];
            swprintf_s(buffer, L"Каардынаты: X=%d, Y=%d", xPos, yPos);

            SetTextColor(hdc, cfColor); // Усталёўваем колер CF
            // Малюем тэкст у самым нізе (DT_BOTTOM)
            DrawText(hdc, buffer, -1, &rect, DT_SINGLELINE | DT_BOTTOM | DT_CENTER);
            EndPaint(hWnd, &ps);
        }
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

// Обработчик сообщений для окна "О программе".
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}

BOOL km_OnCreate(HWND hwnd, LPCREATESTRUCT lpCreateStruct)
{
    hFrame = CreateWindow(
        TEXT("STATIC"),
        TEXT("Дадатковае заданне"), 
        WS_CHILD | WS_VISIBLE | WS_BORDER,
        xPos, yPos,
        cxFrame, cyFrame,
        hwnd,
        NULL,
        lpCreateStruct->hInstance,
        NULL
    );
    return TRUE;
}

