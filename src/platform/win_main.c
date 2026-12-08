/*
 * File: win_main.c
 * Author: Josh Massarella
 * GitHub: https://github.com/Krazay17
 * Created: 2026-12-06
 *
 */
#include <stdio.h>

#include "sol/core.h"
#include "sol/module/platform.h"

#ifndef UNICODE
#define UNICODE
#endif

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

int Platform_Init(SolCore *core)
{
    WindowRef *ref = malloc(sizeof(WindowRef));
    if (!ref)
        return 1;
    core->window_ref = ref;

    HINSTANCE hInstance = GetModuleHandle(NULL);
    const wchar_t CLASS_NAME[] = L"Sample Window Class";
    HICON icon = LoadIcon(hInstance, L"MAIN_ICON");


    WNDCLASS wc = {0};

    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hIcon = icon;

    if (!RegisterClass(&wc))
    {
        printf("RegisterClass failed: %lu\n", GetLastError());
        return 1;
    }

    // Create the window.

    HWND hwnd = CreateWindowEx(
        0,                   // Optional window styles.
        CLASS_NAME,          // Window class
        L"WGPU Test",        // Window text
        WS_OVERLAPPEDWINDOW, // Window style

        // Size and position
        CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,

        NULL,      // Parent window
        NULL,      // Menu
        hInstance, // Instance handle
        NULL       // Additional application data
    );

    if (hwnd == NULL)
    {
        printf("hwnd null, GetLastError: %lu\n", GetLastError());
        return 1;
    }

    ShowWindow(hwnd, 1);

    ref->kind = NATIVEKIND_WIN32;
    ref->as.win32.hInstance = hInstance;
    ref->as.win32.hwnd = hwnd;

    return 0;
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    if (uMsg == WM_DESTROY)
    {
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

bool Platform_Update(SolCore *core)
{
    (void)core;
    MSG msg;
    while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
    {
        if (msg.message == WM_QUIT)
            return false;

        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return true;
}

void Platform_Sleep(double seconds)
{
    if (seconds <= 0.0)
        return;

    uint64_t freq = Platform_ClockFreq();
    uint64_t start = Platform_ClockNow();
    uint64_t target_ticks = start + (uint64_t)(seconds * (double)freq);

    // Coarse sleep for bulk of the wait, leaving ~2 ms margin for scheduler jitter
    double remaining_sec = seconds;
    if (remaining_sec > 0.0025)
    {
        DWORD ms = (DWORD)((remaining_sec - 0.002) * 1000.0);
        if (ms > 0)
            Sleep(ms);
    }

    // Fine wait using QPC ticks
    while (Platform_ClockNow() < target_ticks)
    {
        YieldProcessor();
    }
}

uint64_t Platform_ClockFreq()
{
    static uint64_t freq = 0;
    if (freq == 0)
    {
        LARGE_INTEGER f;
        QueryPerformanceFrequency(&f);
        freq = (uint64_t)f.QuadPart;
    }
    return freq;
}

uint64_t Platform_ClockNow(void)
{
    LARGE_INTEGER count;
    QueryPerformanceCounter(&count);
    return (uint64_t)count.QuadPart;
}
