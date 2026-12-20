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

#define VERTEX_SHADER "resources/shaders/03_AdvancedOpenGL/07_GeometryShader/basic_geometry.vert"
#define GEOMETRY_SHADER "resources/shaders/03_AdvancedOpenGL/07_GeometryShader/house.geom"
#define FRAGMENT_SHADER "resources/shaders/03_AdvancedOpenGL/07_GeometryShader/basic_geometry.frag"

#define BACKPACK_PATH "resources/models/backpack/backpack.obj"

constexpr float k_points[] = {
    -0.5f,  0.5f, 1.0f, 0.0f, 0.0f, // top-left
     0.5f,  0.5f, 0.0f, 1.0f, 0.0f, // top-right
     0.5f, -0.5f, 0.0f, 0.0f, 1.0f, // bottom-right
    -0.5f, -0.5f, 1.0f, 1.0f, 0.0f  // bottom-left
};

SceneGeoShader::SceneGeoShader()
    : Scene(StaticName())
{
    m_object =  new Model(BACKPACK_PATH);
    Material mat = ResourceManager::Get().CreateMaterial("displacement_mat", );
}

SceneGeoShader::~SceneGeoShader()
{
    delete m_object;
    delete m_va;
    delete m_vb;
}

void SceneGeoShader::OnUpdate(double delta_time)
{
    Renderer::Get().SetBackgroundColor(glm::vec4(0.1f, 0.1f, 0.1f, 1.0f));
    // Houses_update();
}


void SceneGeoShader::OnRender()
{
    Renderer::Get().SetBackgroundColor(glm::vec4(0.18f, 0.23f, 0.24f, 1.0f));

    Camera& cam = AppState::Get().GetActiveCamera();
    glm::vec3 cam_pos = cam.GetPosition();

    glm::mat4 projection, model, ModelView, MVP;
    projection = glm::perspective(
        glm::radians(
            cam.GetFov()),
            static_cast<float>(AppState::Get().GetViewport()->GetWidth()) / static_cast<float>(AppState::Get().GetViewport()->GetHeight()),
            AppState::Get().GetNearPlane(),
            AppState::Get().GetFarPlane());

    for (auto& material: m_object->GetAllMaterials()) {
        model = m_object->GetModelMatrix();
        ModelView = cam.GetViewMatrix() * model;
        MVP = projection * ModelView;
        material->SetUniform("model", model);
        material->SetUniform("mvp", MVP);
    }

    // Houses_render();

    Renderer::Get().Draw(*m_object);
}

void SceneGeoShader::OnImGuiRender() { }

#pragma region House
void SceneGeoShader::Houses_constructor()
{
    m_va = new VertexArray();
    m_va->Bind();
    m_vb = new VertexBuffer(k_points, sizeof(k_points));
    m_vb->Bind();
    m_va->SetLayout(*m_vb, 0, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), nullptr);
    m_va->SetLayout(*m_vb, 1, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), reinterpret_cast<void *>(2 * sizeof(float)));

    m_shader = ResourceManager::Get().GetShader(VERTEX_SHADER, FRAGMENT_SHADER, GEOMETRY_SHADER);
}

void SceneGeoShader::Houses_update() { }

void SceneGeoShader::Houses_render()
{
    m_shader->Bind();
    m_va->Bind();
    glDrawArrays(GL_POINTS, 0, 4);
}
#pragma endregion

REGISTER_SCENE(SceneGeoShader);