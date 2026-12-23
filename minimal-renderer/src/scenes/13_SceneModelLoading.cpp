#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "LightDirectional.h"
#include "LightPoint.h"

#include "Renderer.h"
#include "Camera.h"
#include "Material.h"
#include "Model.h"

#include "13_SceneModelLoading.h"

#include "SceneRegistry.h"

constexpr const char* k_backpack_path = "resources/models/backpack/backpack.obj";
constexpr const char* k_sphere_path = "resources/models/sphere.fbx";

SceneModelLoading::SceneModelLoading()
    : Scene(StaticName())
{
    Renderer::Get().SetBackgroundColor(glm::vec4(0.18f, 0.23f, 0.24f, 1.0f));

    Camera& camera = AppState::Get().GetActiveCamera();

    // directional light
    m_directional_light = std::make_unique<DirectionalLight>(
        glm::vec3(1.0f, 1.0f, 1.0f),
        glm::vec3(-1.0f, -1.0f, -1.0f),
        glm::vec3(0.2f),
        glm::vec3(1.0f),
        glm::vec3(1.0f)
    );

    // geometry loading
    m_object = std::make_unique<Model>(k_backpack_path);
}

void SceneModelLoading::OnUpdate(double delta_time)
{
    Camera& cam = AppState::Get().GetActiveCamera();
    glm::vec3 cam_pos = cam.GetPosition();

    glm::mat4 projection, model, model_view, mvp;
    projection = glm::perspective(
        glm::radians(
            cam.GetFov()),
            static_cast<float>(AppState::Get().GetViewport()->GetWidth()) / static_cast<float>(AppState::Get().GetViewport()->GetHeight()),
        0.1f,
        100.0f);

    m_directional_light->Update(projection, cam.GetViewMatrix());

    // geometry
    for (auto& material : m_object->GetAllMaterials())
    {
        model = glm::mat4(1.0);
        model = glm::scale(model, glm::vec3(0.2f));
        model_view = cam.GetViewMatrix() * model;
        mvp = projection * model_view;

        material->SetUniform("model", model);
        material->SetUniform("mvp", mvp);
        //material.SetUniformVec3("material.base_color", glm::vec3(1.0f, 0.0f, 0.0f));
        material->SetUniform("material.shininess", 32.0f);

        material->SetUniform("dir_light.direction", m_directional_light->GetDirection());
        material->SetUniform("dir_light.ambient", m_directional_light->GetAmbient());
        material->SetUniform("dir_light.diffuse", m_directional_light->GetDiffuse());
        material->SetUniform("dir_light.specular", m_directional_light->GetSpecular());
    }
}

void SceneModelLoading::OnRender()
{
    Renderer::Get().SetBackgroundColor(glm::vec4(0.18f, 0.23f, 0.24f, 1.0f));

    // light rendering
    Renderer::Get().Draw(m_directional_light->GetVertArray(), m_directional_light->GetIndexBuffer(), m_directional_light->GetMaterial());

    // geometry rendering
    Renderer::Get().Draw(*m_object);
}

void SceneModelLoading::OnImGuiRender() { }

REGISTER_SCENE(SceneModelLoading);