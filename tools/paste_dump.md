```C

// void Gfx_Update(Gfx *gfx)
// {
//     GfxCtx *ctx = gfx->ctx;
//     wgpuInstanceProcessEvents(ctx->instance);

//     if (!ctx->inited)
//         return;

//     WGPUSurfaceTexture surf_tex = {0};
//     wgpuSurfaceGetCurrentTexture(ctx->surface, &surf_tex);
//     if (surf_tex.status != WGPUSurfaceGetCurrentTextureStatus_SuccessOptimal &&
//         surf_tex.status != WGPUSurfaceGetCurrentTextureStatus_SuccessSuboptimal)
//     {
//         return;
//     }

//     WGPUTextureViewDescriptor view_desc = WGPU_TEXTURE_VIEW_DESCRIPTOR_INIT;
//     WGPUTextureView view = wgpuTextureCreateView(surf_tex.texture, &view_desc);

//     WGPURenderPassColorAttachment color_att = {
//         .nextInChain = NULL,
//         .view = view,
//         .depthSlice = WGPU_DEPTH_SLICE_UNDEFINED,
//         .resolveTarget = NULL,
//         .loadOp = WGPULoadOp_Clear,
//         .storeOp = WGPUStoreOp_Store,
//         .clearValue = {.r = 0.08, .g = 0.09, .b = 0.12, .a = 1.0},
//     };

//     WGPURenderPassDescriptor pass_desc = {
//         .nextInChain = NULL,
//         .label = (WGPUStringView){.data = "triangle_pass", .length = WGPU_STRLEN},
//         .colorAttachmentCount = 1,
//         .colorAttachments = &color_att,
//         .depthStencilAttachment = NULL,
//     };

//     WGPUCommandEncoderDescriptor enc_desc = WGPU_COMMAND_ENCODER_DESCRIPTOR_INIT;
//     WGPUCommandEncoder enc = wgpuDeviceCreateCommandEncoder(ctx->device, &enc_desc);
//     WGPURenderPassEncoder pass = wgpuCommandEncoderBeginRenderPass(enc, &pass_desc);

//     wgpuRenderPassEncoderSetPipeline(pass, ctx->pipelines[PIPE_TRITEST]);
//     wgpuRenderPassEncoderDraw(pass, 3, 1, 0, 0);
//     wgpuRenderPassEncoderEnd(pass);
//     wgpuRenderPassEncoderRelease(pass);

//     WGPUCommandBufferDescriptor cmd_desc = WGPU_COMMAND_BUFFER_DESCRIPTOR_INIT;
//     WGPUCommandBuffer cmd = wgpuCommandEncoderFinish(enc, &cmd_desc);
//     wgpuCommandEncoderRelease(enc);

//     WGPUQueue queue = wgpuDeviceGetQueue(ctx->device);
//     wgpuQueueSubmit(queue, 1, &cmd);
//     wgpuCommandBufferRelease(cmd);
//     wgpuQueueRelease(queue);

//     wgpuSurfacePresent(ctx->surface);
//     wgpuTextureViewRelease(view);
//     wgpuTextureRelease(surf_tex.texture);
// }
