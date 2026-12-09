const RECT = array<vec2f, 6>(
    vec2f(0.0f, 0.0f),
    vec2f(1.0f, 0.0f),
    vec2f(0.0f, 1.0f),
    vec2f(0.0f, 1.0f),
    vec2f(1.0f, 0.0f),
    vec2f(1.0f, 1.0f),
);

struct FrameUniforms {
    view : mat4x4f,
};
@group(0) @binding(0) var<uniform> u_frame : FrameUniforms;

struct VSIn {
    @location(0) rect : vec4f,
    @location(1) color : vec4f,
};
struct VSOut {
    @builtin(position) pos : vec4f,
    @location(0) color : vec4f,
}

@vertex
fn vs_main(
    @builtin(vertex_index) vid : u32,
    in : VSIn,
) -> VSOut {
    var out : VSOut;
    let uv = RECT[vid];
    let world_xy = in.rect.xy + uv * in.rect.zw;

    out.pos = u_frame.view * vec4f(world_xy, 0.0, 1.0);
    out.color = in.color;
    return out;
}

@fragment
fn fs_main(in : VSOut) -> @location(0) vec4f {
    return in.color;
}