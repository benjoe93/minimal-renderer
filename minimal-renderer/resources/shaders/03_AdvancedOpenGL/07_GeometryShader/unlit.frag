#version 330 core

struct Material {
    vec3 base_color;
    sampler2D diffuse;
    sampler2D specular;
    float shininess;
};

in VS_OUT {
    vec3 Normal;
    vec3 FragPos;
    vec2 TexCoords;
};

out vec4 FragColor;

uniform vec3 u_viewPos;
uniform Material material;

void main() {
	// properties
	vec3 norm = normalize(Normal);
	vec3 view_dir = normalize(u_viewPos - FragPos);

    vec4 color_tex = texture(material.diffuse, TexCoords);

	// final color
	FragColor = vec4(color_tex.xyz, 1.0);
}
