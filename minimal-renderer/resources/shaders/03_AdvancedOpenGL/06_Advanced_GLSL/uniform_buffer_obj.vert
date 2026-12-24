#version 330 core
layout (location = 0) in vec3 aPos;

layout (std140) uniform FrameData {
    mat4 view;
    mat4 projection;
    vec4 camera_position;
};

uniform mat4 model;

void main() {
    gl_Position = projection * view * model * vec4(aPos, 1.0);
}