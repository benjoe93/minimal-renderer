#version 330 core

layout (triangles) in;
layout (line_strip, max_vertices = 6) out;

in VS_OUT {
    vec3 Normal;
    vec3 FragPos;
    vec2 TexCoords;
} fs_in[];

void main() {
    gl_Position = gl_in[0].gl_Position + (vec4(fs_in[0].Normal, 1.0) * 1.0);
    EmitVertex();

    gl_Position = gl_in[1].gl_Position + (vec4(fs_in[1].Normal, 1.0) * 1.0);
    EmitVertex();

    gl_Position = gl_in[2].gl_Position + (vec4(fs_in[2].Normal, 1.0) * 1.0);
    EmitVertex();

    EndPrimitive();
}