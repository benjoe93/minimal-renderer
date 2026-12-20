#version 330 core

layout ( location = 0 ) in vec3 aPos;
layout ( location = 1 ) in vec3 aNormal;
layout ( location = 2 ) in vec2 aTexCoord;

out VS_OUT {
    out vec3 Normal;
    out vec3 FragPos;
    out vec2 TexCoords;
} vs_out;

uniform mat4 model;
uniform mat4 mvp;

void main() {
    gl_Position = mvp * vec4(aPos, 1.0);

    vs_out.FragPos = vec3(model * vec4(aPos, 1.0));
    vs_out.Normal = mat3(transpose(inverse(model))) * aNormal;
    vs_out.TexCoords = aTexCoord;
}
