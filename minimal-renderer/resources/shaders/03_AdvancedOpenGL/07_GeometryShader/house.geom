#version 330 core
layout (points) in;
layout (triangle_strip, max_vertices = 5) out;

in VS_OUT {
    vec3 color;
} gs_in[];

out GS_OUT {
    vec3 color;
} gs_out;

void build_house(vec4 position) {
    // House base (vertices 1-4)
    gs_out.color = gs_in[0].color; //gs_in[0] since there's only one input vertex

    // 1:bottom-left
    gl_Position = position + vec4(-0.2, -0.2, 0.0, 0.0);
    EmitVertex();

    // 2:bottom-right
    gl_Position = position + vec4(0.2, -0.2, 0.0, 0.0);
    EmitVertex();

    // 3:top-left
    gl_Position = position + vec4(-0.2, 0.2, 0.0, 0.0);
    EmitVertex();

    // 4:top-right
    gl_Position = position + vec4(0.2, 0.2, 0.0, 0.0);
    EmitVertex();

    // Roof top (vertex 5)
    gs_out.color = vec3(1.0, 1.0, 1.0); // snowy roof
    gl_Position = position + vec4(0.0, 0.4, 0.0, 0.0);
    EmitVertex();

    EndPrimitive();
}

void main() {
    build_house(gl_in[0].gl_Position);
}