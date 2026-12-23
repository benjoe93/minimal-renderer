#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "Renderer.h"
#include "Camera.h"
#include "Material.h"
#include "Model.h"
#include "ResourceManager.h"

#include "14_SceneDepthTesting.h"

#include "SceneRegistry.h"

constexpr const char* k_plane_path = "resources/models/plane.fbx";
constexpr const char* k_box_path = "resources/models/box.fbx";
constexpr const char* k_obj_vert_path = "resources/shaders/03_AdvancedOpenGL/02_StencilTesting/object.vert";
constexpr const char* k_obj_frag_path = "resources/shaders/03_AdvancedOpenGL/02_StencilTesting/object.frag";

SceneDepthTesting::SceneDepthTesting()
    : Scene(StaticName())
{
    Renderer::Get().SetBackgroundColor(glm::vec4(0.18f, 0.23f, 0.24f, 1.0f));

    Camera& camera = AppState::Get().GetActiveCamera();

    // geometry setup
    auto floor = std::make_unique<Model>(k_plane_path);
    floor->SetLocation({0.0f, -0.5f, 0.0f});
    floor->SetRotation({-90.0f, 0.0f, 0.0f});

    auto box1 = std::make_unique<Model>(k_box_path);
    box1->SetLocation({-1.5f, 0.0f, -1.0f});

    auto box2 = std::make_unique<Model>(k_box_path);
    box2->SetLocation({1.5f, 0.0f, 0.0f});

    auto floor_material = std::make_shared<Material>(k_obj_vert_path, k_obj_frag_path);
    floor_material->AddTexture2D("resources/textures/metal.png", "material.diffuse");
    floor->SetMaterialSlot(0, floor_material);

    auto box_material = std::make_shared<Material>(k_obj_vert_path, k_obj_frag_path);
    box_material->AddTexture2D("resources/textures/container.jpg", "material.diffuse");
    box1->SetMaterialSlot(0, box_material);
    box2->SetMaterialSlot(0, box_material);

    m_objects.push_back(std::move(floor));
    m_objects.push_back(std::move(box1));
    m_objects.push_back(std::move(box2));

}

void SceneDepthTesting::OnUpdate(double delta_time) {}

void SceneDepthTesting::OnRender() {
    Renderer::Get().SetBackgroundColor(glm::vec4(0.18f, 0.23f, 0.24f, 1.0f));

    Camera& cam = AppState::Get().GetActiveCamera();
    glm::vec3 cam_pos = cam.GetPosition();

    glm::mat4 projection, model, model_view, mvp;
    projection = glm::perspective(
        glm::radians(
            cam.GetFov()),
            static_cast<float>(AppState::Get().GetViewport()->GetWidth()) / static_cast<float>(AppState::Get().GetViewport()->GetHeight()),
        0.1f,
        100.0f);

    // geometry rendering -  we're doing this here to have the mvp updated right before the draw call even if multiple
    // objects are using the same material
    for (auto& obj : m_objects) {
        for (auto& material : obj->GetAllMaterials()) {
            model = obj->GetModelMatrix();
            model_view = cam.GetViewMatrix() * model;
            mvp = projection * model_view;

            if (!material) continue;
            material->SetUniform("model", model);
            material->SetUniform("mvp", mvp);
        }
        Renderer::Get().Draw(*obj);
    }
}

void SceneDepthTesting::OnImGuiRender() {}

REGISTER_SCENE(SceneDepthTesting);