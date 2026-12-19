#include "webgpu/wgpu.h"
#include "webgpu/webgpu.h"
#include <assert.h>
#include <stdio.h>

#include "sol/core.h"
#include "sol/math.h"
#include "sol/module/gfx.h"
#include "sol/module/platform.h"
#include "sol/module/loader.h"

enum
{
    BINDGROUP_ORTHO,
    BINDGROUP_COUNT,
};
typedef struct
{
    WGPUBindGroup       group;
    WGPUBindGroupLayout layout;
    WGPUBuffer          buffer;
} BindGroups;

typedef struct GfxCtx
{
    bool                     inited;
    WGPUInstance             instance;
    WGPUAdapter              adapter;
    WGPUDevice               device;
    WGPUSurface              surface;
    WGPUSurfaceConfiguration surface_cfg;

    WGPUTexture     frame_texture;
    WGPUTextureView frame_view;

    WGPUCommandEncoder    encoder;
    WGPURenderPassEncoder pass;
    WGPUQueue             queue;

    BindGroups bind_groups[BINDGROUP_COUNT];

    WGPURenderPipeline pipelines[PIPE_COUNT];
    WGPUBuffer         rect_buffer;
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

static void Create_Buffers(GfxCtx *ctx)
{
    printf("Creating Buffers\n");
    // 1. Uniform Buffer (Matrix)
    {
        WGPUBufferDescriptor desc                = WGPU_BUFFER_DESCRIPTOR_INIT;
        desc.size                                = sizeof(mat4);
        desc.usage                               = WGPUBufferUsage_Uniform | WGPUBufferUsage_CopyDst;
        ctx->bind_groups[BINDGROUP_ORTHO].buffer = wgpuDeviceCreateBuffer(ctx->device, &desc);
        WGPUBindGroupLayoutEntry layout_entry    = {0};
        layout_entry.binding                     = 0;
        layout_entry.visibility                  = WGPUShaderStage_Vertex;
        layout_entry.buffer.type                 = WGPUBufferBindingType_Uniform;
        layout_entry.buffer.minBindingSize       = sizeof(mat4);

        WGPUBindGroupLayoutDescriptor layout_desc = {
            .entryCount = 1,
            .entries    = &layout_entry,
        };
        ctx->bind_groups[BINDGROUP_ORTHO].layout = wgpuDeviceCreateBindGroupLayout(ctx->device, &layout_desc);

        WGPUBindGroupEntry bg_entry = {0};
        bg_entry.binding            = 0;
        bg_entry.buffer             = ctx->bind_groups[BINDGROUP_ORTHO].buffer;
        bg_entry.offset             = 0;
        bg_entry.size               = sizeof(mat4);

        WGPUBindGroupDescriptor bg_desc = {
            .layout     = ctx->bind_groups[BINDGROUP_ORTHO].layout,
            .entryCount = 1,
            .entries    = &bg_entry,
            .label      = (WGPUStringView){"Ortho", WGPU_STRLEN},
        };
        ctx->bind_groups[BINDGROUP_ORTHO].group = wgpuDeviceCreateBindGroup(ctx->device, &bg_desc);
    }

    {
        WGPUBufferDescriptor desc = WGPU_BUFFER_DESCRIPTOR_INIT;
        desc.size                 = sizeof(GfxRect) * MAX_RECTS;
        desc.usage                = WGPUBufferUsage_Vertex | WGPUBufferUsage_CopyDst;
        ctx->rect_buffer          = wgpuDeviceCreateBuffer(ctx->device, &desc);
    }
}

static WGPURenderPipeline Build_TriTest(GfxCtx *ctx)
{
    size_t str_len   = 0;
    char  *wgsl_code = Platform_Load_Res("tri_test.wgsl", &str_len);
    if (!wgsl_code)
        return NULL;

    WGPUShaderSourceWGSL wgsl_src = WGPU_SHADER_SOURCE_WGSL_INIT;
    wgsl_src.code                 = (WGPUStringView){.data = wgsl_code, .length = str_len};

    WGPUShaderModuleDescriptor sm_desc = WGPU_SHADER_MODULE_DESCRIPTOR_INIT;
    sm_desc.nextInChain                = &wgsl_src.chain;
    WGPUShaderModule shader            = wgpuDeviceCreateShaderModule(ctx->device, &sm_desc);

    WGPUColorTargetState color_target = {
        .nextInChain = NULL,
        .format      = ctx->surface_cfg.format,
        .blend       = NULL,
        .writeMask   = WGPUColorWriteMask_All,
    };

    WGPUFragmentState frag_state = {
        .nextInChain   = NULL,
        .module        = shader,
        .entryPoint    = (WGPUStringView){.data = "fs_main", .length = WGPU_STRLEN},
        .constantCount = 0,
        .constants     = NULL,
        .targetCount   = 1,
        .targets       = &color_target,
    };

    WGPURenderPipelineDescriptor pipe_desc = WGPU_RENDER_PIPELINE_DESCRIPTOR_INIT;
    pipe_desc.vertex.module                = shader;
    pipe_desc.vertex.entryPoint            = (WGPUStringView){.data = "vs_main", .length = WGPU_STRLEN};
    pipe_desc.primitive.topology           = WGPUPrimitiveTopology_TriangleList;
    pipe_desc.primitive.frontFace          = WGPUFrontFace_CCW;
    pipe_desc.primitive.cullMode           = WGPUCullMode_None;
    pipe_desc.fragment                     = &frag_state;
    pipe_desc.multisample.count            = 1;
    pipe_desc.multisample.mask             = 0xFFFFFFFF;

    WGPURenderPipeline pipeline = wgpuDeviceCreateRenderPipeline(ctx->device, &pipe_desc);
    wgpuShaderModuleRelease(shader); // safe to release once pipeline is created

    return pipeline;
}

static WGPURenderPipeline Build_Rect(GfxCtx *ctx)
{
    size_t str_len   = 0;
    char  *wgsl_code = Platform_Load_Res("square.wgsl", &str_len);
    if (!wgsl_code)
        return NULL;

    WGPUShaderSourceWGSL wgsl_src = WGPU_SHADER_SOURCE_WGSL_INIT;
    wgsl_src.code                 = (WGPUStringView){wgsl_code, str_len};

    WGPUShaderModuleDescriptor sm_desc = WGPU_SHADER_MODULE_DESCRIPTOR_INIT;
    sm_desc.nextInChain                = &wgsl_src.chain;
    WGPUShaderModule shader            = wgpuDeviceCreateShaderModule(ctx->device, &sm_desc);

    WGPUVertexAttribute rect_attrs[2] = {0};
    rect_attrs[0].format              = WGPUVertexFormat_Float32x4;
    rect_attrs[0].offset              = 0;
    rect_attrs[0].shaderLocation      = 0;
    rect_attrs[1].format              = WGPUVertexFormat_Float32x4;
    rect_attrs[1].offset              = offsetof(GfxRect, color);
    rect_attrs[1].shaderLocation      = 1;

    WGPUVertexBufferLayout layouts[1] = {0};
    layouts[0].stepMode               = WGPUVertexStepMode_Instance;
    layouts[0].arrayStride            = sizeof(GfxRect);
    layouts[0].attributeCount         = 2;
    layouts[0].attributes             = rect_attrs;

    WGPUFragmentState frag_state = {
        .module        = shader,
        .entryPoint    = (WGPUStringView){"fs_main", WGPU_STRLEN},
        .constantCount = 0,
        .targetCount   = 1,
        .targets = &(WGPUColorTargetState){.format = ctx->surface_cfg.format, .writeMask = WGPUColorWriteMask_All}};

    WGPUPipelineLayoutDescriptor pipe_layout_desc = {
        .bindGroupLayoutCount = 1,
        .bindGroupLayouts     = &ctx->bind_groups[BINDGROUP_ORTHO].layout,
    };
    WGPUPipelineLayout pipe_layout = wgpuDeviceCreatePipelineLayout(ctx->device, &pipe_layout_desc);

    WGPURenderPipelineDescriptor pipe_desc = WGPU_RENDER_PIPELINE_DESCRIPTOR_INIT;
    pipe_desc.vertex.bufferCount           = 1;
    pipe_desc.vertex.buffers               = layouts;
    pipe_desc.vertex.module                = shader;
    pipe_desc.vertex.entryPoint            = (WGPUStringView){"vs_main", WGPU_STRLEN};
    pipe_desc.primitive                    = (WGPUPrimitiveState){
        .topology = WGPUPrimitiveTopology_TriangleList, .frontFace = WGPUFrontFace_CCW, .cullMode = WGPUCullMode_None};
    pipe_desc.fragment          = &frag_state;
    pipe_desc.multisample.count = 1;
    pipe_desc.multisample.mask  = 0xFFFFFFFF;
    pipe_desc.layout            = pipe_layout;

    WGPURenderPipeline pipeline = wgpuDeviceCreateRenderPipeline(ctx->device, &pipe_desc);
    wgpuPipelineLayoutRelease(pipe_layout);
    wgpuShaderModuleRelease(shader); // safe to release once pipeline is created

    return pipeline;
}

void Build_Pipelines(GfxCtx *ctx)
{
    ctx->pipelines[PIPE_TRITEST] = Build_TriTest(ctx);
    ctx->pipelines[PIPE_RECT]    = Build_Rect(ctx);
}

static void Config_Surface(GfxCtx *ctx, Platform *platform)
{
    WGPUSurfaceDescriptor surface_desc = WGPU_SURFACE_DESCRIPTOR_INIT;
#ifdef _WIN32
    WGPUSurfaceSourceWindowsHWND windows_surface = WGPU_SURFACE_SOURCE_WINDOWS_HWND_INIT;
    windows_surface.hwnd                         = platform->as.win32.hwnd;
    windows_surface.hinstance                    = platform->as.win32.hInstance;
    surface_desc.nextInChain                     = &windows_surface.chain;
#endif
    ctx->surface = wgpuInstanceCreateSurface(ctx->instance, &surface_desc);
    if (!ctx->surface)
    {
        printf("No wgpu surface!\n");
        return;
    }

    WGPUSurfaceConfiguration surface_cfg = {
        .device      = ctx->device,
        .format      = WGPUTextureFormat_RGBA8Unorm,
        .usage       = WGPUTextureUsage_RenderAttachment,
        .width       = platform->width,
        .height      = platform->height,
        .alphaMode   = WGPUCompositeAlphaMode_Auto,
        .presentMode = WGPUPresentMode_Fifo,
    };
    ctx->surface_cfg = surface_cfg;

    wgpuSurfaceConfigure(ctx->surface, &ctx->surface_cfg);
}

static void device_callback(WGPURequestDeviceStatus status, WGPUDevice device, WGPUStringView message,
                            WGPU_NULLABLE void *userdata1, WGPU_NULLABLE void *userdata2)
{
    if (status != WGPURequestDeviceStatus_Success)
    {
        printf("device request failed\n");
        return;
    }
    printf("device found");
    printStringView(message);
    GfxCtx   *ctx      = (GfxCtx *)userdata1;
    Platform *platform = (Platform *)userdata2;
    if (!ctx || !platform)
    {
        printf("device_callback, no ctx");
        return;
    }
    ctx->device = device;
    ctx->queue  = wgpuDeviceGetQueue(device);

    Config_Surface(ctx, platform);
    Create_Buffers(ctx);
    Build_Pipelines(ctx);

    ctx->inited = true;
}

static void adapter_callback(WGPURequestAdapterStatus status, WGPUAdapter adapter, WGPUStringView message,
                             WGPU_NULLABLE void *userdata1, WGPU_NULLABLE void *userdata2)
{
    if (status != WGPURequestAdapterStatus_Success)
    {
        printf("adapter request failed\n");
        return;
    }
    printf("adapter found");
    printStringView(message);
    GfxCtx *ctx = (GfxCtx *)userdata1;
    if (!ctx)
    {
        printf("adapter_callback, no ctx");
        return;
    }
    ctx->adapter = adapter;

    WGPURequestDeviceCallbackInfo device_callback_info = {
        .mode      = WGPUCallbackMode_WaitAnyOnly,
        .callback  = device_callback,
        .userdata1 = userdata1,
        .userdata2 = userdata2,
    };
    WGPUDeviceDescriptor device_desc = WGPU_DEVICE_DESCRIPTOR_INIT;
    wgpuAdapterRequestDevice(adapter, &device_desc, device_callback_info);
}

int Gfx_Init(Gfx *gfx, Platform *platform)
{
    if (!gfx)
        return 1;
    gfx->ctx = calloc(1, sizeof(GfxCtx));
    if (!gfx->ctx)
        return 2;

    gfx->rects = calloc(0xff, sizeof(GfxRect));

    mat4ortho(gfx->ortho, 0.0f, platform->width, platform->height, 0, -1.0f, 1.0f);

    gfx->ctx->instance = wgpuCreateInstance(&WGPU_INSTANCE_DESCRIPTOR_INIT);
    if (!gfx->ctx->instance)
    {
        printf("No webgpu instance found!\n");
        return 1;
    }
    printf("webgpu instance found %p\n", (void *)gfx->ctx->instance);

    WGPURequestAdapterCallbackInfo adaper_callback_info = {
        .mode      = WGPUCallbackMode_WaitAnyOnly,
        .callback  = adapter_callback,
        .userdata1 = gfx->ctx,
        .userdata2 = platform,
    };
    wgpuInstanceRequestAdapter(gfx->ctx->instance, NULL, adaper_callback_info);

    return 0;
}

void Gfx_Deinit(Gfx *gfx)
{
    wgpuSurfaceRelease(gfx->ctx->surface);
    wgpuInstanceRelease(gfx->ctx->instance);
    free(gfx->ctx);
}
// return is renderable
bool Gfx_Resize(Gfx *gfx, u32 width, u32 height)
{
    if (!gfx || !gfx->ctx || width == 0 || height == 0)
        return false;
    GfxCtx *ctx = gfx->ctx;
    if ((ctx->surface_cfg.width != width || ctx->surface_cfg.height != height))
    {
        ctx->surface_cfg.width  = width;
        ctx->surface_cfg.height = height;
        wgpuSurfaceConfigure(ctx->surface, &ctx->surface_cfg);
        mat4ortho(gfx->ortho, 0.0f, (float)width, (float)height, 0, -1.0f, 1.0f);
    }
    return true;
}

void Gfx_UploadBuffers(Gfx *gfx, Loader *loader)
{
    // for(int i = 0;i<loader->)
    // loader->loaded_images->uploaded
}

void Gfx_Start(Gfx *gfx)
{
    GfxCtx *ctx = gfx->ctx;
    wgpuInstanceProcessEvents(ctx->instance);

    if (!ctx->inited || gfx->started)
        return;

    wgpuQueueWriteBuffer(ctx->queue, ctx->bind_groups[BINDGROUP_ORTHO].buffer, 0, gfx->ortho, sizeof(mat4));

    WGPUSurfaceTexture st = WGPU_SURFACE_TEXTURE_INIT;
    wgpuSurfaceGetCurrentTexture(ctx->surface, &st);

    switch (st.status)
    {
    case WGPUSurfaceGetCurrentTextureStatus_SuccessOptimal:
    case WGPUSurfaceGetCurrentTextureStatus_SuccessSuboptimal:
        break;
    default:
        if (st.texture)
            wgpuTextureRelease(st.texture);
        wgpuSurfaceConfigure(ctx->surface, &ctx->surface_cfg);
        printf("GetCurrentTexture skipped: status=%d (w=%u, h=%u)\n", (int)st.status, ctx->surface_cfg.width,
               ctx->surface_cfg.height);
        return;
    }
    if (!st.texture)
        return;

    ctx->frame_texture = st.texture;
    ctx->frame_view    = wgpuTextureCreateView(ctx->frame_texture, NULL);

    WGPURenderPassColorAttachment color_att = {
        .view       = ctx->frame_view,
        .depthSlice = WGPU_DEPTH_SLICE_UNDEFINED,
        .loadOp     = WGPULoadOp_Clear,
        .storeOp    = WGPUStoreOp_Store,
        .clearValue = {0.08, 0.09, 0.12, 1.0},
    };

    WGPURenderPassDescriptor pass_desc = {
        .colorAttachmentCount = 1,
        .colorAttachments     = &color_att,
    };

    WGPUCommandEncoderDescriptor enc_desc = WGPU_COMMAND_ENCODER_DESCRIPTOR_INIT;
    ctx->encoder                          = wgpuDeviceCreateCommandEncoder(ctx->device, &enc_desc);
    ctx->pass                             = wgpuCommandEncoderBeginRenderPass(ctx->encoder, &pass_desc);

    gfx->started = true;
}

void Gfx_End(Gfx *gfx)
{
    GfxCtx *ctx = gfx->ctx;
    if (!gfx->started)
        return;
    wgpuRenderPassEncoderEnd(ctx->pass);
    wgpuRenderPassEncoderRelease(ctx->pass);
    ctx->pass = NULL;

    WGPUCommandBufferDescriptor cmd_desc = WGPU_COMMAND_BUFFER_DESCRIPTOR_INIT;
    WGPUCommandBuffer           cmd      = wgpuCommandEncoderFinish(ctx->encoder, &cmd_desc);
    wgpuCommandEncoderRelease(ctx->encoder);
    ctx->encoder = NULL;

    wgpuQueueSubmit(ctx->queue, 1, &cmd);
    wgpuCommandBufferRelease(cmd);

#ifndef __EMSCRIPTEN__
    wgpuSurfacePresent(ctx->surface);
#endif

    wgpuTextureViewRelease(ctx->frame_view);
    ctx->frame_view = NULL;
    wgpuTextureRelease(ctx->frame_texture);
    ctx->frame_texture = NULL;

    gfx->started = false;
}

void Gfx_Draw_Rectangle(Gfx *gfx, const GfxRect *rects, u32 count)
{
    if (!gfx || !gfx->started || !rects || count == 0)
        return;
    GfxCtx *ctx = gfx->ctx;

    if (count > MAX_RECTS)
        count = MAX_RECTS;

    wgpuQueueWriteBuffer(ctx->queue, ctx->rect_buffer, 0, rects, sizeof(GfxRect) * count);
    wgpuRenderPassEncoderSetPipeline(ctx->pass, ctx->pipelines[PIPE_RECT]);
    wgpuRenderPassEncoderSetBindGroup(ctx->pass, 0, ctx->bind_groups[BINDGROUP_ORTHO].group, 0, NULL);
    wgpuRenderPassEncoderSetVertexBuffer(ctx->pass, 0, ctx->rect_buffer, 0, WGPU_WHOLE_SIZE);
    wgpuRenderPassEncoderDraw(ctx->pass, 6, count, 0, 0);
}

void Gfx_Flush(Gfx *gfx)
{
    if (!gfx || !gfx->started)
        return;
    Gfx_Draw_Rectangle(gfx, gfx->rects, gfx->rects_count);
    gfx->rects_count = 0;
}