/*
 * File: platform.h
 * Author: Josh Massarella
 * GitHub: https://github.com/Krazay17
 * Created: 2026-12-06
 *
 */
#pragma once
#include "sol/types.h"

typedef enum
{
    NATIVEKIND_WIN32,
    NATIVEKIND_LINUX,
} NativeKind;

typedef struct
{
    void *hwnd;
    void *hInstance;
} Win32Ref;

typedef struct
{
    void         *display;
    unsigned long window;
} LinuxRef;

typedef struct Platform
{
    NativeKind kind;
    union {
        Win32Ref win32;
        LinuxRef linux;
    } as;
    u32  width;
    u32  height;
    bool is_resizing;
} Platform;

int      Platform_Init(Platform *platform, u32 width, u32 height);
void     Platform_Deinit(Platform *platform);
bool     Platform_Update(Platform *platform, User *user);
uint64_t Platform_ClockFreq();
uint64_t Platform_ClockNow();
void     Platform_Sleep(double seconds);

SolRes Platform_Load_Res(const char *res_name, SolResFlags flags);
char  *Platform_Load_File(const char *path, size_t *out_len);

void Platform_Free_Res(SolRes *res);