#include "Light.h"
#include "VertexArray.h"
#include "VertexBuffer.h"
#include "IndexBuffer.h"
#include "Material.h"

constexpr Log::Group k_log_light{"Light"};
constexpr float k_light_scale = 0.1f;

/* QUAD DEFINITION */
constexpr float k_vertices[] = {
    // Position            // UV
    // Front face (z = -0.5)
    -0.5f, -0.5f, -0.5f,   0.0f, 0.0f,  // Bottom-left
     0.5f, -0.5f, -0.5f,   1.0f, 0.0f,  // Bottom-right
     0.5f,  0.5f, -0.5f,   1.0f, 1.0f,  // Top-right
    -0.5f,  0.5f, -0.5f,   0.0f, 1.0f,  // Top-left
};
constexpr GLuint k_indices[] = {
    0, 1, 2,    // Front face (z = -0.5)
    2, 3, 0,
};

constexpr size_t k_vertex_count = 4;
constexpr size_t k_index_count = 6;
constexpr size_t k_floats_per_vertex = 5;
constexpr size_t k_buffer_size = k_vertex_count * k_floats_per_vertex * sizeof(float);

Light::Light(const glm::vec3& position, const glm::vec3& ambient, const glm::vec3& diffuse, const glm::vec3& specular)
    : m_position(position), m_ambient(ambient), m_diffuse(diffuse), m_specular(specular)
{
    m_vao = std::make_unique<VertexArray>();
    m_vao->Bind();

    m_vbo = std::make_unique<VertexBuffer>(k_vertices, k_buffer_size);
    m_vbo->Bind();

    m_ebo = std::make_unique<IndexBuffer>(k_indices, k_index_count);
    m_ebo->Bind();

    m_vao->SetLayout(*m_vbo, 0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), nullptr);
    m_vao->SetLayout(*m_vbo, 1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), reinterpret_cast<void *>(3 * sizeof(float)));

    m_material = std::make_unique<Material>("resources/shaders/common/light.vert", "resources/shaders/common/light.frag");

    m_vao->Unbind();
    m_vbo->Unbind();
    m_ebo->Unbind();
}

Light::~Light() = default;

void Light::Update(const glm::mat4& projection, const glm::mat4& camera_view)
{
    glm::mat4 model = glm::translate(glm::mat4(1.0f), m_position);
    model = glm::scale(model, glm::vec3(k_light_scale));

    const glm::mat4 mvp = projection * camera_view * model;

    m_material->SetUniform("mvp", mvp);
    m_material->SetUniform("u_lightColor", m_diffuse);
}
