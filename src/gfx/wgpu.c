#include <stdio.h>
#include "webgpu/webgpu.h"
#include "webgpu/wgpu.h"

#include "sol/core.h"
#include "sol/module/gfx.h"
#include "sol/module/platform.h"

#include "i_wgpu.h"

// static const char *TRIANGLE_WGSL =
//     "@vertex\n"
//     "fn vs_main(@builtin(vertex_index) idx: u32) -> @builtin(position) vec4f {\n"
//     "    var pos = array<vec2f, 3>(\n"
//     "        vec2f( 0.0,  0.5),\n"
//     "        vec2f(-0.5, -0.5),\n"
//     "        vec2f( 0.5, -0.5)\n"
//     "    );\n"
//     "    return vec4f(pos[idx], 0.0, 1.0);\n"
//     "}\n"
//     "@fragment\n"
//     "fn fs_main() -> @location(0) vec4f {\n"
//     "    return vec4f(1.0, 0.35, 0.1, 1.0);\n"
//     "}\n";

typedef struct GfxCtx
{
    WGPUInstance instance;
    WGPUAdapter adapter;
    WGPUDevice device;
    WGPUSurface surface;
    WGPUTextureFormat surface_format;
    WGPURenderPipeline pipelines[PIPELINEKIND_COUNT];
    bool inited;
} GfxCtx;

void printStringView(WGPUStringView view)
{
    if (view.data == NULL || view.length == 0)
    {
        printf("\n");
        return;
    }
    if (view.length == WGPU_STRLEN)
    {
        printf("%s\n", view.data);
    }
    else
    {
        printf("%.*s\n", (int)view.length, view.data);
    }
}

static WGPURenderPipeline Build_TriTest(GfxCtx *ctx)
{
    WGPUShaderSourceWGSL wgsl_src = WGPU_SHADER_SOURCE_WGSL_INIT;
    wgsl_src.code = (WGPUStringView){.data = TRIANGLE_WGSL, .length = WGPU_STRLEN};

    WGPUShaderModuleDescriptor sm_desc = WGPU_SHADER_MODULE_DESCRIPTOR_INIT;
    sm_desc.nextInChain = &wgsl_src.chain;
    WGPUShaderModule shader = wgpuDeviceCreateShaderModule(ctx->device, &sm_desc);

    WGPUColorTargetState color_target = {
        .nextInChain = NULL,
        .format = ctx->surface_format,
        .blend = NULL,
        .writeMask = WGPUColorWriteMask_All,
    };

    WGPUFragmentState frag_state = {
        .nextInChain = NULL,
        .module = shader,
        .entryPoint = (WGPUStringView){.data = "fs_main", .length = WGPU_STRLEN},
        .constantCount = 0,
        .constants = NULL,
        .targetCount = 1,
        .targets = &color_target,
    };

    WGPURenderPipelineDescriptor pipe_desc = WGPU_RENDER_PIPELINE_DESCRIPTOR_INIT;
    pipe_desc.vertex.module = shader;
    pipe_desc.vertex.entryPoint = (WGPUStringView){.data = "vs_main", .length = WGPU_STRLEN};
    pipe_desc.primitive.topology = WGPUPrimitiveTopology_TriangleList;
    pipe_desc.primitive.frontFace = WGPUFrontFace_CCW;
    pipe_desc.primitive.cullMode = WGPUCullMode_None;
    pipe_desc.fragment = &frag_state;
    pipe_desc.multisample.count = 1;
    pipe_desc.multisample.mask = 0xFFFFFFFF;

    WGPURenderPipeline pipeline = wgpuDeviceCreateRenderPipeline(ctx->device, &pipe_desc);
    wgpuShaderModuleRelease(shader); // safe to release once pipeline is created

    return pipeline;
}

void Build_Pipelines(GfxCtx *ctx)
{
    ctx->pipelines[PIPELINEKIND_TRITEST] = Build_TriTest(ctx);
}

static void device_callback(WGPURequestDeviceStatus status, WGPUDevice device, WGPUStringView message, WGPU_NULLABLE void *userdata1, WGPU_NULLABLE void *userdata2)
{
    if (status != WGPURequestDeviceStatus_Success)
    {
        printf("device request failed\n");
        return;
    }
    printf("device found");
    printStringView(message);
    GfxCtx *ctx = (GfxCtx *)userdata1;
    ctx->device = device;
    ctx->inited = true;
}

static void adapter_callback(WGPURequestAdapterStatus status, WGPUAdapter adapter, WGPUStringView message, WGPU_NULLABLE void *userdata1, WGPU_NULLABLE void *userdata2)
{
    if (status != WGPURequestAdapterStatus_Success)
    {
        printf("adapter request failed\n");
        return;
    }
    printf("adapter found");
    printStringView(message);
    GfxCtx *ctx = (GfxCtx *)userdata1;
    ctx->adapter = adapter;

    WGPURequestDeviceCallbackInfo device_callback_info = {
        .mode = WGPUCallbackMode_WaitAnyOnly,
        .callback = device_callback,
        .userdata1 = userdata1,
    };
    WGPUDeviceDescriptor device_desc = WGPU_DEVICE_DESCRIPTOR_INIT;
    wgpuAdapterRequestDevice(adapter, &device_desc, device_callback_info);
}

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
    printf("webgpu instance found %p\n", (void *)ctx->instance);

    WGPURequestAdapterCallbackInfo adaper_callback_info = {
        .mode = WGPUCallbackMode_WaitAnyOnly,
        .callback = adapter_callback,
        .userdata1 = ctx,
    };
    wgpuInstanceRequestAdapter(ctx->instance, NULL, adaper_callback_info);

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

    ctx->surface_format = WGPUTextureFormat_RGBA8Unorm;
    WGPUSurfaceConfiguration surface_cfg = {
        .device = ctx->device,
        .format = ctx->surface_format,
        .usage = WGPUTextureUsage_RenderAttachment,
        .width = core->width,
        .height = core->height,
        .alphaMode = WGPUCompositeAlphaMode_Auto,
        .presentMode = WGPUPresentMode_Fifo,
    };

    wgpuSurfaceConfigure(ctx->surface, &surface_cfg);

    Build_Pipelines(ctx);

    return 0;
}

void Gfx_Deinit(Gfx *gfx)
{
    wgpuSurfaceRelease(gfx->ctx->surface);
    wgpuInstanceRelease(gfx->ctx->instance);
    free(gfx->ctx);
    free(gfx);
}

void Gfx_Update(Gfx *gfx)
{
    GfxCtx *ctx = gfx->ctx;
    wgpuInstanceProcessEvents(ctx->instance);

    if (!ctx->inited)
        return;

    WGPUSurfaceTexture surf_tex = {0};
    wgpuSurfaceGetCurrentTexture(ctx->surface, &surf_tex);
    if (surf_tex.status != WGPUSurfaceGetCurrentTextureStatus_SuccessOptimal &&
        surf_tex.status != WGPUSurfaceGetCurrentTextureStatus_SuccessSuboptimal)
    {
        return;
    }

    WGPUTextureViewDescriptor view_desc = WGPU_TEXTURE_VIEW_DESCRIPTOR_INIT;
    WGPUTextureView view = wgpuTextureCreateView(surf_tex.texture, &view_desc);

    WGPURenderPassColorAttachment color_att = {
        .nextInChain = NULL,
        .view = view,
        .depthSlice = WGPU_DEPTH_SLICE_UNDEFINED,
        .resolveTarget = NULL,
        .loadOp = WGPULoadOp_Clear,
        .storeOp = WGPUStoreOp_Store,
        .clearValue = {.r = 0.08, .g = 0.09, .b = 0.12, .a = 1.0},
    };

    WGPURenderPassDescriptor pass_desc = {
        .nextInChain = NULL,
        .label = (WGPUStringView){.data = "triangle_pass", .length = WGPU_STRLEN},
        .colorAttachmentCount = 1,
        .colorAttachments = &color_att,
        .depthStencilAttachment = NULL,
    };

    WGPUCommandEncoderDescriptor enc_desc = WGPU_COMMAND_ENCODER_DESCRIPTOR_INIT;
    WGPUCommandEncoder enc = wgpuDeviceCreateCommandEncoder(ctx->device, &enc_desc);
    WGPURenderPassEncoder pass = wgpuCommandEncoderBeginRenderPass(enc, &pass_desc);

    wgpuRenderPassEncoderSetPipeline(pass, ctx->pipelines[PIPELINEKIND_TRITEST]);
    wgpuRenderPassEncoderDraw(pass, 3, 1, 0, 0);
    wgpuRenderPassEncoderEnd(pass);
    wgpuRenderPassEncoderRelease(pass);

    WGPUCommandBufferDescriptor cmd_desc = WGPU_COMMAND_BUFFER_DESCRIPTOR_INIT;
    WGPUCommandBuffer cmd = wgpuCommandEncoderFinish(enc, &cmd_desc);
    wgpuCommandEncoderRelease(enc);

    WGPUQueue queue = wgpuDeviceGetQueue(ctx->device);
    wgpuQueueSubmit(queue, 1, &cmd);
    wgpuCommandBufferRelease(cmd);
    wgpuQueueRelease(queue);

    wgpuSurfacePresent(ctx->surface);
    wgpuTextureViewRelease(view);
    wgpuTextureRelease(surf_tex.texture);
}