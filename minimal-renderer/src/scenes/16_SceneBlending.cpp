#include <map>
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "Renderer.h"
#include "Camera.h"
#include "IndexBuffer.h"
#include "Texture2D.h"
#include "Material.h"
#include "Model.h"
#include "ResourceManager.h"

#include "16_SceneBlending.h"

#include <ranges>

#include "SceneRegistry.h"

constexpr const char* k_obj_vert_path = "resources/shaders/03_AdvancedOpenGL/02_StencilTesting/object.vert";
constexpr const char* k_obj_frag_path = "resources/shaders/03_AdvancedOpenGL/02_StencilTesting/object.frag";
constexpr const char* k_trans_vert_path = "resources/shaders/03_AdvancedOpenGL/03_Blending/window.vert";
constexpr const char* k_trans_frag_path = "resources/shaders/03_AdvancedOpenGL/03_Blending/window.frag";
constexpr const char* k_mask_vert_path = "resources/shaders/03_AdvancedOpenGL/03_Blending/grass.vert";
constexpr const char* k_mask_frag_path = "resources/shaders/03_AdvancedOpenGL/03_Blending/grass.frag";

SceneBlending::SceneBlending()
    : Scene(StaticName())
{
    Renderer::Get().SetFaceCulling(false);

    m_window_loc.emplace_back(-1.5f, 0.0f, -0.48f);
    m_window_loc.emplace_back( 1.5f, 0.0f,  0.51f);
    m_window_loc.emplace_back( 0.0f, 0.0f,  0.7f);
    m_window_loc.emplace_back(-0.3f, 0.0f, -2.3f);
    m_window_loc.emplace_back( 0.5f, 0.0f, -0.6f);

    m_vegetation_loc.emplace_back( 0.5f, -0.25f,  0.48f);
    m_vegetation_loc.emplace_back(-2.5f, -0.25f, -0.51f);
    m_vegetation_loc.emplace_back( 0.0f, -0.25f,  0.2f);

    // geometry setup
    auto floor = std::make_unique<Model>("resources/models/plane.fbx");
    floor->SetLocation({0.0f, -0.5f, 0.0f});
    floor->SetRotation({-90.0f, 0.0f, 0.0f});
    auto box1 = std::make_unique<Model>("resources/models/box.fbx");
    box1->SetLocation({-1.5f, 0.0f, -1.0f});
    auto box2 = std::make_unique<Model>("resources/models/box.fbx");
    box2->SetLocation({1.5f, 0.0f, 0.0f});

    auto floor_material = std::make_shared<Material>(k_obj_vert_path, k_obj_frag_path);
    floor_material->AddTexture2D("resources/textures/metal.png", "material.diffuse");
    auto box_material = std::make_shared<Material>(k_obj_vert_path, k_obj_frag_path);
    box_material->AddTexture2D("resources/textures/container.jpg", "material.diffuse");

    floor->SetMaterialSlot(0, floor_material);
    box1->SetMaterialSlot(0, box_material);
    box2->SetMaterialSlot(0, box_material);

    m_objects.push_back(std::move(floor));
    m_objects.push_back(std::move(box1));
    m_objects.push_back(std::move(box2));

    // windows
    auto window_material = std::make_shared<Material>(k_trans_vert_path, k_trans_frag_path);
    window_material->AddTexture2D("resources/textures/window.png", "material.diffuse");

    for (auto location : m_window_loc)
    {
        auto window = std::make_unique<Model>("resources/models/plane.fbx");
        window->SetLocation(location);
        window->SetRotation({0.0f, 0.0f, 180.0f});
        window->SetScale(glm::vec3(0.1f));
        window->SetMaterialSlot(0, window_material);
        m_transparent_objects.push_back(std::move(window));
    }

    // grass
    auto grass_material = std::make_shared<Material>(k_mask_vert_path, k_mask_frag_path);
    auto grass_tex = ResourceManager::Get().GetTexture2D("resources/textures/grass.png", true);
    grass_tex->SetWrappingHorizontal(GL_CLAMP_TO_EDGE);
    grass_tex->SetWrappingVertical(GL_CLAMP_TO_EDGE);
    grass_material->AddTexture("material.diffuse", grass_tex);

    for (auto location : m_vegetation_loc)
    {
        auto grass = std::make_unique<Model>("resources/models/plane.fbx");
        grass->SetLocation(location);
        grass->SetRotation({0.0f, 0.0f, 180.0f});
        grass->SetScale(glm::vec3(0.1f));
        grass->SetMaterialSlot(0, grass_material);
        m_objects.push_back(std::move(grass));
    }
}

void SceneBlending::OnUpdate(double delta_time) {
    Renderer::Get().SetBackgroundColor(glm::vec4(0.1f, 0.1f, 0.1f, 1.0f));
}

void SceneBlending::OnRender()
{
    // sort transparent objects based on distance from camera
    std::map<float, Model*> sorted;
    for (const auto & transparent_object : m_transparent_objects)
    {
        float distance = glm::length(AppState::Get().GetActiveCamera().GetPosition() - transparent_object->GetLocation());
        sorted[distance] = transparent_object.get();
    }

    Camera& cam = AppState::Get().GetActiveCamera();
    glm::mat4 projection, model_view, mvp;
    projection = glm::perspective(
        glm::radians(cam.GetFov()),
        static_cast<float>(AppState::Get().GetViewport()->GetWidth()) / static_cast<float>(AppState::Get().GetViewport()->GetHeight()),
        AppState::Get().GetNearPlane(),
        AppState::Get().GetFarPlane()
    );

    for (auto& obj : m_objects) {
        model_view = cam.GetViewMatrix() * obj->GetModelMatrix();
        mvp = projection * model_view;

        for (auto mat : obj->GetAllMaterials()) {
            mat->SetUniform("mvp", mvp);
        }

        Renderer::Get().Draw(*obj);
    }

    // render object in reverse distance order
    for (auto obj : sorted | std::views::values | std::views::reverse) {
        model_view = cam.GetViewMatrix() * obj->GetModelMatrix();
        mvp = projection * model_view;

        for (auto mat : obj->GetAllMaterials()) {
            mat->SetUniform("mvp", mvp);
        }

        Renderer::Get().Draw(*obj);
    }
}

void SceneBlending::OnImGuiRender() { }

REGISTER_SCENE(SceneBlending);