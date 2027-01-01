#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "LightDirectional.h"
#include "LightPoint.h"

#include "Camera.h"
#include "Material.h"
#include "Model.h"
#include "Renderer.h"

#include "13_SceneModelLoading.h"

#include "SceneRegistry.h"
#include "ui/Inspector.h"

constexpr const char* k_backpack_path = "resources/models/backpack/backpack.obj";
constexpr const char* k_sphere_path = "resources/models/sphere.fbx";

SceneModelLoading::SceneModelLoading()
    : Scene(StaticName())
{
    Renderer::Get().SetBackgroundColor(glm::vec4(0.18f, 0.23f, 0.24f, 1.0f));

    Camera& camera = AppState::Get().GetActiveCamera();

    // directional light
    m_directional_light = std::make_unique<DirectionalLight>(
        Transform{{1.0f, 1.0f, 1.0f}},
        glm::vec3(0.2f),
        glm::vec3(1.0f),
        glm::vec3(1.0f)
    );
    m_directional_light->SetDirection(glm::vec3(-1.0f, -1.0f, -1.0f));

    // geometry loading
    m_object = std::make_unique<Model>(k_backpack_path);
    m_object->SetScale(0.2f);
}

void SceneModelLoading::OnUpdate(double delta_time)
{
    Camera& cam = AppState::Get().GetActiveCamera();
    glm::vec3 cam_pos = cam.GetPosition();

    glm::mat4 projection, model, model_view, mvp;
    projection = cam.GetProjectionMatrix();

    m_directional_light->Update(projection, cam.GetViewMatrix());

    // geometry
    for (const auto& material : m_object->GetAllMaterials())
    {
        model = m_object->GetTransformMatrix();
        model_view = cam.GetViewMatrix() * model;
        mvp = projection * model_view;

        material->SetUniform("model", model);
        material->SetUniform("mvp", mvp);
        material->SetUniform("material.shininess", 32.0f);
        material->SetUniform("u_viewPos", cam.GetPosition());

        material->SetUniform("dir_light.direction", m_directional_light->GetDirection());
        material->SetUniform("dir_light.ambient", m_directional_light->GetAmbient());
        material->SetUniform("dir_light.diffuse", m_directional_light->GetDiffuse());
        material->SetUniform("dir_light.specular", m_directional_light->GetSpecular());
    }
}

void SceneModelLoading::OnRender()
{
    Renderer::Get().SetBackgroundColor(glm::vec4(0.18f, 0.23f, 0.24f, 1.0f));

    // geometry rendering
    Renderer::Get().Draw(*m_object);

    // light rendering
    Renderer::Get().Draw(m_directional_light->GetEditorModel());
}

void SceneModelLoading::OnInspect() {
    Scene::OnInspect();
    Inspector::Group("Backpack",  [&] {
        m_object->Inspect();
    });
}

REGISTER_SCENE(SceneModelLoading);
