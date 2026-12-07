#include <stdio.h>
#include "webgpu/webgpu.h"
#include "webgpu/wgpu.h"

#include "sol/core.h"
#include "sol/module/gfx.h"
#include "sol/module/platform.h"

typedef struct GfxCtx
{
    WGPUInstance instance;
    WGPUSurface surface;
} GfxCtx;

int Gfx_Init(SolCore *core)
{
    Gfx *gfx = malloc(sizeof(Gfx));
    if (!gfx)
        return 1;
    core->gfx = gfx;
    GfxCtx *ctx = malloc(sizeof(GfxCtx));
    if (!ctx)
        return 2;
    gfx->ctx = ctx;

    ctx->instance = wgpuCreateInstance(&WGPU_INSTANCE_DESCRIPTOR_INIT);
    if (!ctx->instance)
    {
        printf("No webgpu instance found!\n");
        return 1;
    }
    printf("webhpu instance found %p\n", (void *)ctx->instance);
    WGPUSurfaceDescriptor surface_desc = WGPU_SURFACE_DESCRIPTOR_INIT;

#ifdef _WIN32
    WGPUSurfaceSourceWindowsHWND windows_surface = WGPU_SURFACE_SOURCE_WINDOWS_HWND_INIT;
    windows_surface.hwnd = core->window_ref->as.win32.hwnd;
    windows_surface.hinstance = core->window_ref->as.win32.hInstance;
    surface_desc.nextInChain = &windows_surface.chain;
#endif

    ctx->surface = wgpuInstanceCreateSurface(ctx->instance, &surface_desc);
    if (!ctx->surface)
    {
        printf("No wgpu surface!\n");
        return 1;
    }
    WGPUGlobalReport report = {0};
    wgpuGenerateReport(ctx->instance, &report);
    printf("Report: %lld\n", report.surfaces.numAllocated);

    return 0;
}

void Gfx_Deinit(Gfx *gfx)
{
    wgpuSurfaceRelease(gfx->ctx->surface);
    wgpuInstanceRelease(gfx->ctx->instance);
    free(gfx->ctx);
    free(gfx);
}