#include <unordered_map>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "vendor/imgui/imgui.h"

#include "Renderer.h"
#include "Camera.h"
#include "Material.h"
#include "Mesh.h"
#include "Model.h"
#include "TextureCubemap.h"
#include "ResourceManager.h"

#include "20_SceneCubemap.h"

#include <ranges>

#include "SceneRegistry.h"

constexpr const char* k_obj_vert_path = "resources/shaders/03_AdvancedOpenGL/02_StencilTesting/object.vert";
constexpr const char* k_obj_frag_path = "resources/shaders/03_AdvancedOpenGL/02_StencilTesting/object.frag";
constexpr const char* k_cube_vert_path = "resources/shaders/03_AdvancedOpenGL/05_Cubemap/cubemap.vert";
constexpr const char* k_cube_frag_path = "resources/shaders/03_AdvancedOpenGL/05_Cubemap/cubemap.frag";
constexpr const char* k_reflection_vert_path = "resources/shaders/03_AdvancedOpenGL/05_Cubemap/reflection.vert";
constexpr const char* k_reflection_frag_path = "resources/shaders/03_AdvancedOpenGL/05_Cubemap/reflection.frag";
constexpr const char* k_refraction_vert_path = "resources/shaders/03_AdvancedOpenGL/05_Cubemap/reflection.vert";
constexpr const char* k_refraction_frag_path = "resources/shaders/03_AdvancedOpenGL/05_Cubemap/refraction.frag";

static std::unordered_map<CubeSide, std::string> textures_faces = {
    { CubeSide::FRONT,    "resources/textures/skybox/front.jpg", },
    { CubeSide::BACK,     "resources/textures/skybox/back.jpg", },
    { CubeSide::TOP,      "resources/textures/skybox/top.jpg", },
    { CubeSide::BOTTOM,   "resources/textures/skybox/bottom.jpg", },
    { CubeSide::LEFT,     "resources/textures/skybox/left.jpg", },
    { CubeSide::RIGHT,    "resources/textures/skybox/right.jpg" }
};
static std::vector<float> skybox_verts = {
    -1.0f,  1.0f, -1.0f,
    -1.0f, -1.0f, -1.0f,
     1.0f, -1.0f, -1.0f,
     1.0f, -1.0f, -1.0f,
     1.0f,  1.0f, -1.0f,
    -1.0f,  1.0f, -1.0f,

    -1.0f, -1.0f,  1.0f,
    -1.0f, -1.0f, -1.0f,
    -1.0f,  1.0f, -1.0f,
    -1.0f,  1.0f, -1.0f,
    -1.0f,  1.0f,  1.0f,
    -1.0f, -1.0f,  1.0f,

     1.0f, -1.0f, -1.0f,
     1.0f, -1.0f,  1.0f,
     1.0f,  1.0f,  1.0f,
     1.0f,  1.0f,  1.0f,
     1.0f,  1.0f, -1.0f,
     1.0f, -1.0f, -1.0f,

    -1.0f, -1.0f,  1.0f,
    -1.0f,  1.0f,  1.0f,
     1.0f,  1.0f,  1.0f,
     1.0f,  1.0f,  1.0f,
     1.0f, -1.0f,  1.0f,
    -1.0f, -1.0f,  1.0f,

    -1.0f,  1.0f, -1.0f,
     1.0f,  1.0f, -1.0f,
     1.0f,  1.0f,  1.0f,
     1.0f,  1.0f,  1.0f,
    -1.0f,  1.0f,  1.0f,
    -1.0f,  1.0f, -1.0f,

    -1.0f, -1.0f, -1.0f,
    -1.0f, -1.0f,  1.0f,
     1.0f, -1.0f, -1.0f,
     1.0f, -1.0f, -1.0f,
    -1.0f, -1.0f,  1.0f,
     1.0f, -1.0f,  1.0f
};

SceneCubemap::SceneCubemap()
    : Scene(StaticName())
{
    m_skybox_vao = std::make_unique<VertexArray>();
    m_skybox_vao->Bind();

    m_skybox_vbo = std::make_unique<VertexBuffer>(skybox_verts.data(), skybox_verts.size() * sizeof(float));
    m_skybox_vbo->Bind();

    m_skybox_vao->SetLayout(*m_skybox_vbo, 0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);

    m_skybox_material = std::make_shared<Material>(k_cube_vert_path, k_cube_frag_path);
    m_cubemap = ResourceManager::Get().GetCubemap(textures_faces);
    m_skybox_material->AddTexture("cubemap", m_cubemap);

    ConstructScene();
}

void SceneCubemap::OnUpdate(double delta_time)
{
    Renderer::Get().SetBackgroundColor(glm::vec4(0.1f, 0.1f, 0.1f, 1.0f));

    switch (m_active_mode) {
        case 0:
            SetNormalScene();
            break;
        case 1:
            SetReflectionScene();
            break;
        case 2:
            SetRefractionScene();
            break;
    }
}

void SceneCubemap::OnRender()
{
    Camera& cam = AppState::Get().GetActiveCamera();
    glm::mat4 projection, model_view, mvp;
    projection = glm::perspective(
        glm::radians(cam.GetFov()),
        static_cast<float>(AppState::Get().GetViewport()->GetWidth()) / static_cast<float>(AppState::Get().GetViewport()->GetHeight()),
        AppState::Get().GetNearPlane(),
        AppState::Get().GetFarPlane());

    for (auto& obj : m_objects) {
        model_view = cam.GetViewMatrix() * obj->GetModelMatrix();
        mvp = projection * model_view;

        for (Material* mat : obj->GetAllMaterials()) {
            mat->SetUniform("mvp", mvp);
            mat->SetUniform("model", obj->GetModelMatrix());
            mat->SetUniform("camera_position", cam.GetPosition());
        }

        Renderer::Get().Draw(*obj);
    }

    // Optimization: Rendering skybox after the scene is done so fragments covered by the scene doesn't need to be re-rendered.
    glm::mat4 view = glm::mat4(glm::mat3(cam.GetViewMatrix())); // removes translation
    mvp = projection * view;
    m_skybox_material->SetUniform("mvp", mvp);

    Renderer::Get().SetDepthFunction(TestingFunc::LEQUAL);
    Renderer::Get().Draw(*m_skybox_vao, static_cast<int>(skybox_verts.size()), m_skybox_material.get());
    Renderer::Get().SetDepthFunction(TestingFunc::LESS);
}

void SceneCubemap::OnImGuiRender()
{
    ImGui::Begin(m_name.c_str());

    ImGui::Combo("View Mode", &m_active_mode, m_view_modes, 3);

    ImGui::End();
}

void SceneCubemap::ConstructScene()
{
    auto floor = std::make_unique<Model>("resources/models/plane.fbx");
    floor->SetLocation({0.0f, -0.5f, 0.0f});
    floor->SetRotation({-90.0f, 0.0f, 0.0f});
    auto box1 = std::make_unique<Model>("resources/models/box.fbx");
    box1->SetLocation({-1.5f, 0.0f, -1.0f});
    auto box2 = std::make_unique<Model>("resources/models/box.fbx");
    box2->SetLocation({1.5f, 0.0f, 0.0f});

    m_floor_material = std::make_shared<Material>(k_obj_vert_path, k_obj_frag_path);
    m_floor_material->AddTexture2D("resources/textures/metal.png", "material.diffuse");

    m_box_material = std::make_shared<Material>(k_obj_vert_path, k_obj_frag_path);
    m_box_material->AddTexture2D("resources/textures/container.jpg", "material.diffuse");

    floor->SetMaterialSlot(0, m_floor_material);
    box1->SetMaterialSlot(0, m_box_material);
    box2->SetMaterialSlot(0, m_box_material);

    m_objects.push_back(std::move(floor));
    m_objects.push_back(std::move(box1));
    m_objects.push_back(std::move(box2));

    m_reflection_material = std::make_shared<Material>(k_reflection_vert_path, k_reflection_frag_path);
    m_reflection_material->AddTexture("cubemap", m_cubemap);

    m_refraction_material = std::make_shared<Material>(k_refraction_vert_path, k_refraction_frag_path);
    m_refraction_material->AddTexture("cubemap", m_cubemap);
}

void SceneCubemap::SetNormalScene() {

    m_objects[0]->SetMaterialSlot(0, m_floor_material);
    for (auto& obj : m_objects | std::views::drop(1)) {
        obj->SetMaterialSlot(0, m_box_material);
    }
}

void SceneCubemap::SetReflectionScene()
{

    for (auto& obj : m_objects) {
        obj->SetMaterialSlot(0, m_reflection_material);
    }
}

void SceneCubemap::SetRefractionScene()
{

    for (auto& obj : m_objects) {
        obj->SetMaterialSlot(0, m_refraction_material);
    }
}

REGISTER_SCENE(SceneCubemap);