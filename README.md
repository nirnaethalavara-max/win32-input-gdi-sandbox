# win32-input-gdi-sandbox — Апрацоўка ўводу мышы і клавіятуры ў Win32 API (Варыянт 8)

*[Беларуская](#беларуская) | [English](#english)*

---

## Беларуская

Навучальны дэсктопны праект на мове **C++** з выкарыстаннем **Win32 API** і **Windows GDI**, прысвечаны апрацоўцы паведамленняў ад клавіятуры і мышы, кіраванню даччынымі вокнамі і інтэрактыўнаму маляванню.

### Апісанне модуляў

* **`SpPr1-6_Variant8.cpp` (Індывідуальнае заданне, варыянт 8)**
  Інтэрактыўнае Win32-прыкладанне з беларускамоўным інтэрфейсам:
  * **Рэжым малявання (`F2` / `F3`):** уключэнне і выключэнне адсочвання руху мышы (`WM_MOUSEMOVE`) з адмалёўкай бесперапыннай фіялетавай лініі (`RGB(128, 0, 255)`) і абнаўленнем статусу ў загалоўку акна.
  * **Кіраванне акном-рамкай (`Z`, `X`, `C`, `V`):** перамяшчэнне даччынага акна-рамкі (`STATIC` памерам `200×200`) па кліенцкай вобласці з крокам 8 пікселяў (`MoveWindow`) і дынамічным вывадам бягучых каардынат (`X`, `Y`) у ніжняй частцы галоўнага акна (`DrawText`).
  * **Маркеры ўнутры рамкі:** пры заціснутай левай кнопцы мышы (`MK_LBUTTON`) кожнае 10-е паведамленне руху ў межах рамкі малюе чырвоны трохвугольны маркер (`Polygon`).

* **Дэманстрацыйны праект (Перахоп паведамленняў уводу)**
  Дадатак для маніторынгу ўсіх асноўных падзей клавіятуры і мышы ў рэальным часе з выкарыстаннем макрасаў узломшчыкаў паведамленняў (`HANDLE_MSG` з `<windowsx.h>`):
  * адсочванне `WM_CHAR`, `WM_KEYDOWN` / `WM_KEYUP`, сістэмных клавіш (`WM_SYSKEYDOWN` / `WM_SYSKEYUP`), адзінарных і падвойных клікаў мышы (`WM_LBUTTONDOWN`, `WM_LBUTTONDBLCLK`, `WM_LBUTTONUP`);
  * змена колеру тэксту каардынат у залежнасці ад заціснутых мадыфікатараў (`Ctrl`, `Shift`, `LButton`, `RButton`);
  * вольнае маляванне ліній з захопам курсора (`SetCapture` / `ReleaseCapture`).

### Тэхналогіі і патрабаванні
* **Мова:** C++
* **API:** Windows API (Win32, GDI, `<windowsx.h>`)
* **Асяроддзе распрацоўкі:** Microsoft Visual Studio (Windows SDK 10.0)
* **Платформы зборкі:** `x64`, `Win32` (`Debug` / `Release`)

### Зборка і запуск
1. Клануйце рэпазіторый або спампуйце архіў з кодам.
2. Адкрыйце файл рашэння (`.sln`) або файл праекта (`.vcxproj`) у **Visual Studio**.
3. Абярыце патрэбны праект як стартавы (**Set as Startup Project**) і націсніце `Ctrl + F5` для зборкі і запуску.

---

## English

An educational **C++** desktop project built with the **Win32 API** and **Windows GDI**, demonstrating keyboard and mouse input handling, child window manipulation, and interactive drawing.

### Modules Overview

* **`SpPr1-6_Variant8.cpp` (Individual Task, Variant 8)**
  An interactive Win32 application with a Belarusian-language interface:
  * **Drawing Mode (`F2` / `F3`):** toggles cursor tracking (`WM_MOUSEMOVE`) to draw a continuous purple trail (`RGB(128, 0, 255)`) while updating the status in the window title bar.
  * **Frame Window Control (`Z`, `X`, `C`, `V`):** moves a `200×200` child frame window (`STATIC`) across the client area in 8-pixel steps (`MoveWindow`) and dynamically displays its current `(X, Y)` coordinates at the bottom of the main window (`DrawText`).
  * **In-Frame Markers:** while holding the left mouse button (`MK_LBUTTON`) inside the frame bounds, every 10th move event draws a red triangular marker (`Polygon`).

* **Input Monitoring Demo Project**
  A real-time event monitor for keyboard and mouse messages built using `<windowsx.h>` message crackers (`HANDLE_MSG`):
  * tracks `WM_CHAR`, `WM_KEYDOWN` / `WM_KEYUP`, system keys (`WM_SYSKEYDOWN` / `WM_SYSKEYUP`), and mouse clicks/double-clicks (`WM_LBUTTONDOWN`, `WM_LBUTTONDBLCLK`, `WM_LBUTTONUP`);
  * dynamically changes coordinate text color based on active key/button modifiers (`Ctrl`, `Shift`, `LButton`, `RButton`);
  * supports freehand drawing with mouse capture (`SetCapture` / `ReleaseCapture`).

### Tech Stack & Requirements
* **Language:** C++
* **API:** Windows API (Win32, GDI, `<windowsx.h>`)
* **IDE:** Microsoft Visual Studio (Windows SDK 10.0)
* **Build Platforms:** `x64`, `Win32` (`Debug` / `Release`)

### Build & Run
1. Clone the repository or download the source archive.
2. Open the `.sln` solution file or `.vcxproj` project file in **Visual Studio**.
3. Set the desired project as the **Startup Project** and press `Ctrl + F5` to build and run.
