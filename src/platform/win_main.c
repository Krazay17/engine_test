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
#include "sol/module/user.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

int Platform_Init(SolCore *core, u32 width, u32 height)
{
    Platform *ref = malloc(sizeof(Platform));
    if (!ref)
        return 1;
    core->platform         = ref;
    core->platform->width  = width;
    core->platform->height = height;

    HINSTANCE  hInstance    = GetModuleHandle(NULL);
    const char CLASS_NAME[] = "Sample Window Class";
    HICON      icon         = LoadIcon(hInstance, "MAIN_ICON");

    WNDCLASS wc = {0};

    wc.lpfnWndProc   = WindowProc;
    wc.hInstance     = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hIcon         = icon;

    if (!RegisterClass(&wc))
    {
        printf("RegisterClass failed: %lu\n", GetLastError());
        return 1;
    }

    // Create the window.

    HWND hwnd = CreateWindowEx(0,                   // Optional window styles.
                               CLASS_NAME,          // Window class
                               "WGPU Test",         // Window text
                               WS_OVERLAPPEDWINDOW, // Window style

                               // Size and position
                               CW_USEDEFAULT, CW_USEDEFAULT, width, height,

                               NULL,         // Parent window
                               NULL,         // Menu
                               hInstance,    // Instance handle
                               ref // Additional application data
    );

    if (hwnd == NULL)
    {
        printf("hwnd null, GetLastError: %lu\n", GetLastError());
        return 1;
    }

    ShowWindow(hwnd, 1);

    ref->kind               = NATIVEKIND_WIN32;
    ref->as.win32.hInstance = hInstance;
    ref->as.win32.hwnd      = hwnd;

    return 0;
}

void Platform_Deinit(Platform *platform)
{
    free(platform);
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    if (uMsg == WM_NCCREATE)
    {
        const CREATESTRUCT *cs = (const CREATESTRUCT *)lParam;
        SetWindowLongPtr(hwnd, GWLP_USERDATA, (LONG_PTR)cs->lpCreateParams);
    }
    Platform *platform = (Platform *)GetWindowLongPtr(hwnd, GWLP_USERDATA);

    switch (uMsg)
    {
    case WM_SIZE:
        if (platform)
        {
            if (wParam != SIZE_MINIMIZED)
            {
                platform->width  = (u32)LOWORD(lParam);
                platform->height = (u32)HIWORD(lParam);
                printf("Wid: %u\n", platform->width);
            }
            else
            {
                platform->width  = 0;
                platform->height = 0;
            }
        }
        return 0;

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

bool Platform_Update(SolCore *core)
{
    MSG       msg;
    Platform *platform = core->platform;
    (void)platform;
    while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
    {
        switch (msg.message)
        {
        case WM_QUIT:
            return false;
        case WM_SYSKEYDOWN:
            User_OnKey(core->user, msg.wParam, true);
            break;
        case WM_SYSKEYUP:
            User_OnKey(core->user, msg.wParam, false);
            break;
        case WM_KEYDOWN:
            User_OnKey(core->user, msg.wParam, true);
            break;
        case WM_KEYUP:
            User_OnKey(core->user, msg.wParam, false);
            break;
        case WM_LBUTTONDOWN:
            User_OnMouse(core->user, SOL_MOUSE_LEFT, true);
            break;
        case WM_LBUTTONUP:
            User_OnMouse(core->user, SOL_MOUSE_LEFT, false);
            break;
        case WM_RBUTTONDOWN:
            User_OnMouse(core->user, SOL_MOUSE_RIGHT, true);
            break;
        case WM_RBUTTONUP:
            User_OnMouse(core->user, SOL_MOUSE_RIGHT, false);
            break;
        case WM_MBUTTONDOWN:
            User_OnMouse(core->user, SOL_MOUSE_MIDDLE, true);
            break;
        case WM_MBUTTONUP:
            User_OnMouse(core->user, SOL_MOUSE_MIDDLE, false);
            break;
        }
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return true;
}

void Platform_Sleep(double seconds)
{
    if (seconds <= 0.0)
        return;

    uint64_t freq         = Platform_ClockFreq();
    uint64_t start        = Platform_ClockNow();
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

char *Platform_Load_File(const char *path, size_t *out_len)
{
    FILE *f = fopen(path, "rb");
    if (!f)
    {
        fprintf(stderr, "Failed to open shader file: %s\n", path);
        return NULL;
    }

    if (fseek(f, 0, SEEK_END) != 0)
    {
        fclose(f);
        return NULL;
    }
    long size = ftell(f);
    if (size < 0)
    {
        fclose(f);
        return NULL;
    }
    rewind(f);

    char *buf = malloc((size_t)size + 1);
    if (!buf)
    {
        fclose(f);
        return NULL;
    }

    size_t read = fread(buf, 1, (size_t)size, f);
    fclose(f);

    buf[read] = '\0';
    if (out_len)
    {
        *out_len = read;
    }
    return buf;
}

char *Platform_Load_Res(const char *res_name, size_t *out_len)
{
    if (out_len)
    {
        *out_len = 0;
    }
    if (!res_name)
    {
        return NULL;
    }

    HMODULE mod      = GetModuleHandle(NULL);
    HRSRC   res_info = FindResource(mod, res_name, RT_RCDATA);
    if (!res_info)
    {
        fprintf(stderr, "FindResourceA failed for RCDATA '%s' (err=%lu)\n", res_name, GetLastError());

        return Platform_Load_File(res_name, out_len);
    }

    DWORD size = SizeofResource(mod, res_info);
    if (size == 0)
    {
        fprintf(stderr, "Empty RCDATA '%s'\n", res_name);
        return NULL;
    }

    HGLOBAL res_handle = LoadResource(mod, res_info);
    if (!res_handle)
    {
        fprintf(stderr, "LoadResource failed for RCDATA '%s' (err=%lu)\n", res_name, GetLastError());
        return NULL;
    }

    const void *data = LockResource(res_handle);
    if (!data)
    {
        fprintf(stderr, "LockResource failed for RCDATA '%s'\n", res_name);
        return NULL;
    }

    /* Copy into a heap buffer with a trailing '\0' so string APIs are safe */
    char *copy = malloc((size_t)size + 1);
    if (!copy)
    {
        return NULL;
    }

    memcpy(copy, data, (size_t)size);
    copy[size] = '\0';

    if (out_len)
    {
        *out_len = (size_t)size;
    }
    return copy;
}