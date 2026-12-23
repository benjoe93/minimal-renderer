#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Renderer.h"
#include "Mesh.h"
#include "Model.h"
#include "ResourceManager.h"
#include "Shader.h"

#include "22_SceneGeometryShader.h"

#include "Camera.h"
#include "Material.h"
#include "SceneRegistry.h"

constexpr const char* k_vertex_shader = "resources/shaders/03_AdvancedOpenGL/07_GeometryShader/basic_geometry.vert";
constexpr const char* k_geometry_shader = "resources/shaders/03_AdvancedOpenGL/07_GeometryShader/house.geom";
constexpr const char* k_fragment_shader = "resources/shaders/03_AdvancedOpenGL/07_GeometryShader/basic_geometry.frag";
constexpr const char* k_backpack_path = "resources/models/backpack/backpack.obj";

constexpr float k_points[] = {
    -0.5f,  0.5f, 1.0f, 0.0f, 0.0f, // top-left
     0.5f,  0.5f, 0.0f, 1.0f, 0.0f, // top-right
     0.5f, -0.5f, 0.0f, 0.0f, 1.0f, // bottom-right
    -0.5f, -0.5f, 1.0f, 1.0f, 0.0f  // bottom-left
};

SceneGeoShader::SceneGeoShader()
    : Scene(StaticName())
{
    m_object =  new Model(k_backpack_path);
    std::shared_ptr<Material> mat = std::make_shared<Material>(k_vertex_shader, k_fragment_shader, k_geometry_shader);
}

SceneGeoShader::~SceneGeoShader()
{
    delete m_object;
    delete m_vao;
    delete m_vbo;
}

void SceneGeoShader::OnUpdate(double delta_time)
{
    Renderer::Get().SetBackgroundColor(glm::vec4(0.1f, 0.1f, 0.1f, 1.0f));
    // UpdateHouse();
}


void SceneGeoShader::OnRender()
{
    Renderer::Get().SetBackgroundColor(glm::vec4(0.18f, 0.23f, 0.24f, 1.0f));

    Camera& cam = AppState::Get().GetActiveCamera();
    glm::vec3 cam_pos = cam.GetPosition();

    glm::mat4 projection, model, model_view, mvp;
    projection = glm::perspective(
        glm::radians(
            cam.GetFov()),
            static_cast<float>(AppState::Get().GetViewport()->GetWidth()) / static_cast<float>(AppState::Get().GetViewport()->GetHeight()),
            AppState::Get().GetNearPlane(),
            AppState::Get().GetFarPlane());

    for (auto& material: m_object->GetAllMaterials()) {
        model = m_object->GetModelMatrix();
        model_view = cam.GetViewMatrix() * model;
        mvp = projection * model_view;
        material->SetUniform("model", model);
        material->SetUniform("mvp", mvp);
    }

    // RenderHouse();

    Renderer::Get().Draw(*m_object);
}

void SceneGeoShader::OnImGuiRender() { }

#pragma region House
void SceneGeoShader::ConstructHouse()
{
    m_vao = new VertexArray();
    m_vao->Bind();
    m_vbo = new VertexBuffer(k_points, sizeof(k_points));
    m_vbo->Bind();
    m_vao->SetLayout(*m_vbo, 0, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), nullptr);
    m_vao->SetLayout(*m_vbo, 1, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), reinterpret_cast<void *>(2 * sizeof(float)));

    m_shader = ResourceManager::Get().GetShader(k_vertex_shader, k_fragment_shader, k_geometry_shader);
}

void SceneGeoShader::UpdateHouse() { }

void SceneGeoShader::RenderHouse()
{
    m_shader->Bind();
    m_vao->Bind();
    glDrawArrays(GL_POINTS, 0, 4);
}
#pragma endregion

REGISTER_SCENE(SceneGeoShader);