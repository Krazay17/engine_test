#include "i_wgpu.h"

const char *TRIANGLE_WGSL =
    "@vertex\n"
    "fn vs_main(@builtin(vertex_index) idx: u32) -> @builtin(position) vec4f {\n"
    "    var pos = array<vec2f, 3>(\n"
    "        vec2f( 0.0,  0.5),\n"
    "        vec2f(-0.5, -0.5),\n"
    "        vec2f( 0.5, -0.5)\n"
    "    );\n"
    "    return vec4f(pos[idx], 0.0, 1.0);\n"
    "}\n"
    "@fragment\n"
    "fn fs_main() -> @location(0) vec4f {\n"
    "    return vec4f(1.0, 0.35, 0.1, 1.0);\n"
    "}\n";