#include "Light.h"
#include "Material.h"
#include "Model.h"
#include "ui/Inspector.h"

constexpr Log::Group k_log_light{"Light"};
constexpr float k_light_scale = 0.1f;

/* QUAD DEFINITION */
const std::vector<Vertex> k_vertices{
    Vertex{{-0.5f, -0.5f, -0.5f}, {}, {0.0f, 0.0f}}, // Bottom-left
    Vertex{{ 0.5f, -0.5f, -0.5f}, {}, {1.0f, 0.0f}}, // Bottom-right
    Vertex{{ 0.5f,  0.5f, -0.5f}, {}, {1.0f, 1.0f}}, // Top-right
    Vertex{{-0.5f,  0.5f, -0.5f}, {}, {0.0f, 1.0f}}, // Top-left
};
const std::vector<GLuint> k_indices{
    0, 1, 2,    // Front face (z = -0.5)
    2, 3, 0,
};

constexpr size_t k_vertex_count = 4;
constexpr size_t k_index_count = 6;
constexpr size_t k_floats_per_vertex = 5;
constexpr size_t k_buffer_size = k_vertex_count * k_floats_per_vertex * sizeof(float);

Light::Light(const Transform& transform, const glm::vec3& ambient, const glm::vec3& diffuse, const glm::vec3& specular)
    : Entity(transform), m_ambient(ambient), m_diffuse(diffuse), m_specular(specular)
{
    std::vector<std::unique_ptr<Mesh>> meshes;
    meshes.push_back(std::make_unique<Mesh>(k_vertices, k_indices));
    m_editor_model = std::make_unique<Model>(std::move(meshes));
    auto mat = std::make_shared<Material>("resources/shaders/common/light.vert", "resources/shaders/common/light.frag");
    mat->AddTexture2D("resources/textures/common/point_light.png", "u_lightTexture");
    m_editor_model->SetMaterialSlot(0, mat);
}

Light::~Light() = default;

void Light::Update(const glm::mat4& projection, const glm::mat4& camera_view)
{
    glm::mat4 model = glm::translate(glm::mat4(1.0f), m_transform.location);
    model = glm::scale(model, glm::vec3(k_light_scale));

    const glm::mat4 mvp = projection * camera_view * model;

    for (const auto& mat: m_editor_model->GetAllMaterials()) {
        mat->SetUniform("mvp", mvp);
        mat->SetUniform("u_lightColor", m_diffuse);
    }
}

void Light::Inspect() {
    Entity::Inspect();
    Inspector::Group("Light", [&] {
        Inspector::AddColor("Color Ambient", m_ambient);
        Inspector::AddColor("Color Diffuse", m_diffuse);
        Inspector::AddColor("Color Specular", m_specular);
    });
}
