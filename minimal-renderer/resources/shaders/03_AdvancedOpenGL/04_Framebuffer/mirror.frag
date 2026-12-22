#version 330 core

out vec4 FragColor;

in vec2 TexCoords;

uniform sampler2D screenTexture;

void main()
{
    float mask = 1.0;
    if (TexCoords.x < 0.01 || TexCoords.x > 0.99 || TexCoords.y < 0.05 || TexCoords.y > 0.95) {
        mask = 0.2;
    }
    vec4 scene_out = texture(screenTexture, TexCoords) * vec4(vec3(mask), 1.0);

    FragColor = scene_out;
}
