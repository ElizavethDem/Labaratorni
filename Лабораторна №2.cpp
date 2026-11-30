#include <windows.h>
#include <iostream>
#include <cmath>
#include <algorithm>

using namespace std;

//Координати трикутника та точки
static float ax, ay, bx, by, cx, cy, px, py;
static COLORREF pointColor;

//Обчислення площі трикутника
static float area(const float x1, const float y1, const float x2, const float y2, const float x3, const float y3) {
    return abs((x1 * (y2 - y3) + x2 * (y3 - y1) + x3 * (y1 - y2)) / 2.0f);
}

//Малювання
// NOLINTNEXTLINE
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wp, LPARAM lp) {
    if (uMsg == WM_PAINT) {
        PAINTSTRUCT ps;
        const HDC hdc = BeginPaint(hwnd, &ps); // NOLINT

        RECT rect;
        GetClientRect(hwnd, &rect);
        const auto wWidth = static_cast<float>(rect.right - rect.left);
        const auto wHeight = static_cast<float>(rect.bottom - rect.top);


        //Знаходимо мінімуми та максимуми серед усіх точок
        const float minX = min({ax, bx, cx, px});
        const float maxX = max({ax, bx, cx, px});
        const float minY = min({ay, by, cy, py});
        const float maxY = max({ay, by, cy, py});

        float totalWidth = maxX - minX;
        float totalHeight = maxY - minY;

        //Якщо користувач ввів однакові точки, щоб не ламався код
        if (totalWidth == 0) totalWidth = 1;
        if (totalHeight == 0) totalHeight = 1;

        //Рахуємо масштаб
        const float scaleX = (wWidth * 0.7f) / totalWidth;
        const float scaleY = (wHeight * 0.7f) / totalHeight;
        const float scale = min(scaleX, scaleY);

        //Центр сцени
        const float sceneCenterX = (minX + maxX) / 2.0f;
        const float sceneCenterY = (minY + maxY) / 2.0f;

        //Центр екрана
        const float screenCenterX = wWidth / 2.0f;
        const float screenCenterY = wHeight / 2.0f;

        //Координати відносно центру сцени
        const auto drawAX = static_cast<int>(screenCenterX + (ax - sceneCenterX) * scale);
        const auto drawAY = static_cast<int>(screenCenterY + (ay - sceneCenterY) * scale);

        const auto drawBX = static_cast<int>(screenCenterX + (bx - sceneCenterX) * scale);
        const auto drawBY = static_cast<int>(screenCenterY + (by - sceneCenterY) * scale);

        const auto drawCX = static_cast<int>(screenCenterX + (cx - sceneCenterX) * scale);
        const auto drawCY = static_cast<int>(screenCenterY + (cy - sceneCenterY) * scale);

        const auto drawPX = static_cast<int>(screenCenterX + (px - sceneCenterX) * scale);
        const auto drawPY = static_cast<int>(screenCenterY + (py - sceneCenterY) * scale);

        //Малюємо трикутник
        HPEN pen = CreatePen(PS_SOLID, 2, RGB(255, 255, 255));
        SelectObject(hdc, pen);

        MoveToEx(hdc, drawAX, drawAY, nullptr);
        LineTo(hdc, drawBX, drawBY);
        LineTo(hdc, drawCX, drawCY);
        LineTo(hdc, drawAX, drawAY);

        //Малюємо точку, яку перевіряємо
        HBRUSH brush = CreateSolidBrush(pointColor);
        SelectObject(hdc, brush);
        Ellipse(hdc, drawPX - 7, drawPY - 7, drawPX + 7, drawPY + 7);

        //Очищення
        DeleteObject(pen);
        DeleteObject(brush);
        EndPaint(hwnd, &ps);
        return 0;
    }
    if (uMsg == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hwnd, uMsg, wp, lp);
}



int main() {
    cout << "Enter Triangle A (X Y): ";
    cin >> ax >> ay;
    cout << "Enter Triangle B (X Y): ";
    cin >> bx >> by;
    cout << "Enter Triangle C (X Y): ";
    cin >> cx >> cy;
    cout << "Enter Point P (X Y): ";
    cin >> px >> py;

    const float mainArea = area(ax, ay, bx, by, cx, cy);
    float a1 = area(px, py, bx, by, cx, cy);
    float a2 = area(ax, ay, px, py, cx, cy);
    float a3 = area(ax, ay, bx, by, px, py);


    //Перевірка на ребро
    if (a1 < 0.01f or a2 < 0.01f or a3 < 0.01f) {
        float minX = min({ax, bx, cx}), maxX = max({ax, bx, cx});
        float minY = min({ay, by, cy}), maxY = max({ay, by, cy});

        if (px >= minX - 0.01f && px <= maxX + 0.01f && py >= minY - 0.01f && py <= maxY + 0.01f) {
            cout << "RESULT: ON THE EDGE\n";
            pointColor = RGB(255, 255, 0);
        } else {
            cout << "RESULT: OUTSIDE\n";
            pointColor = RGB(255, 0, 0);
        }
    }
    //Перевірка всередині
    else if (abs(mainArea - (a1 + a2 + a3)) < 0.1f) {
        cout << "RESULT: INSIDE\n";
        pointColor = RGB(0, 255, 0);
    }
    //Зовні
    else {
        cout << "RESULT: OUTSIDE\n";
        pointColor = RGB(255, 0, 0);
    }

    WNDCLASS wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = GetModuleHandle(nullptr);
    wc.lpszClassName = "FixedGeometryClass";
    wc.hbrBackground = CreateSolidBrush(RGB(20, 20, 20));

    RegisterClass(&wc);

    [[maybe_unused]] HWND hwnd = CreateWindowEx(
        0, "FixedGeometryClass", "Fixed Geometry Visualizer",
        WS_OVERLAPPEDWINDOW + WS_VISIBLE,
        100, 100, 800, 600, nullptr, nullptr, GetModuleHandle(nullptr), nullptr
    );

    MSG msg = {};
    while (GetMessage(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}
