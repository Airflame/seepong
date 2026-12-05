#include "seepong.h"
#include <stdio.h>

#define DEBUG 1
#define WINDOW_WIDTH  800
#define WINDOW_HEIGHT 600
#define PLAYER_WIDTH  20
#define PLAYER_HEIGHT 150

static const wchar_t CLASS_NAME[] = L"SeepongWindowClass";

static PLAYER leftPlayer  = { .x = PLAYER_WIDTH / 2, .y = WINDOW_HEIGHT / 2, .width = PLAYER_WIDTH, .height = PLAYER_HEIGHT };
static PLAYER rightPlayer = { .x = WINDOW_WIDTH - PLAYER_WIDTH / 2, .y = WINDOW_HEIGHT / 2, .width = PLAYER_WIDTH, .height = PLAYER_HEIGHT };

static LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg) {
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);

            const RECT left  = getRect(&leftPlayer);
            const RECT right = getRect(&rightPlayer);
            FillRect(hdc, &left,  GetStockObject(BLACK_BRUSH));
            FillRect(hdc, &right, GetStockObject(BLACK_BRUSH));

            EndPaint(hwnd, &ps);
            return 0;
        }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PWSTR pCmdLine, int nCmdShow)
{
    #ifdef DEBUG
        AllocConsole();
        freopen("CONOUT$", "w", stdout);
        freopen("CONOUT$", "w", stderr);
    #endif

    (void)hPrevInstance;
    (void)pCmdLine;

    WNDCLASSEXW wc = {0};
    wc.cbSize        = sizeof(wc);
    wc.style         = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc   = WindowProc;
    wc.hInstance     = hInstance;
    wc.hCursor       = LoadCursorW(NULL, IDC_ARROW);
    wc.hIcon         = LoadIconW(NULL, IDI_APPLICATION);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = CLASS_NAME;

    if (!RegisterClassExW(&wc)) {
        MessageBoxW(NULL, L"Failed to register window class.", L"Error", MB_ICONERROR);
        return 1;
    }

    const DWORD style = WS_OVERLAPPEDWINDOW;
    RECT rect = {.left = 0, .top = 0, .right = WINDOW_WIDTH, .bottom = WINDOW_HEIGHT};
    AdjustWindowRect(&rect, style, FALSE);

    HWND hwnd = CreateWindowExW(
        0, CLASS_NAME, L"seepong", style,
        CW_USEDEFAULT, CW_USEDEFAULT,
        rect.right - rect.left, rect.bottom - rect.top,
        NULL, NULL, hInstance, NULL);

    if (!hwnd) {
        MessageBoxW(NULL, L"Failed to create window.", L"Error", MB_ICONERROR);
        return 1;
    }

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    LARGE_INTEGER freq, prev, now;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&prev);

    MSG msg = {0};
    BOOL running = TRUE;
    while (running) {
        while (PeekMessageW(&msg, NULL, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                running = FALSE;
                break;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (!running) break;
        QueryPerformanceCounter(&now);
        double deltaTime = (double)(now.QuadPart - prev.QuadPart) / (double)freq.QuadPart;
        prev = now;

        printf("%f: %f\n", (double)freq.QuadPart, deltaTime);

        InvalidateRect(hwnd, NULL, FALSE);
    }
    return (int)msg.wParam;
}
