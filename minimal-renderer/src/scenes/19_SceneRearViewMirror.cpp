#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "vendor/imgui/imgui.h"

#include "Renderer.h"
#include "Camera.h"
#include "Material.h"
#include "Mesh.h"
#include "Model.h"
#include "Framebuffer.h"
#include "RenderTarget.h"

#include "19_SceneRearViewMirror.h"

#include "SceneRegistry.h"

constexpr const char* k_obj_vert_path = "resources/shaders/03_AdvancedOpenGL/02_StencilTesting/object.vert";
constexpr const char* k_obj_frag_path = "resources/shaders/03_AdvancedOpenGL/02_StencilTesting/object.frag";

static std::vector<Vertex> verts = {
           // positions          // normals          // texCoords
    Vertex({-0.5f,  0.9f, 0.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}), // top left
    Vertex({-0.5f,  0.4f, 0.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}), // bot left
    Vertex({ 0.5f,  0.4f, 0.0f}, {1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}), // bot right
    Vertex({ 0.5f,  0.9f, 0.0f}, {1.0f, 0.0f, 0.0f}, {1.0f, 1.0f}), // top right
};
static std::vector<unsigned int> indices = {
    0, 1, 2,
    0, 2, 3
};

SceneRearViewMirror::SceneRearViewMirror()
    : Scene(StaticName())
{
    // framebuffer configuration
    m_framebuffer = std::make_unique<Framebuffer>();

    // create a color attachment texture
    m_framebuffer->AttachRenderTarget(
        AttachmentTarget::COLOR0,
        AppState::Get().GetViewport()->GetWidth(),
        AppState::Get().GetViewport()->GetHeight(),
        3
    );

    // create a renderbuffer object for depth and stencil attachment (we won't be sampling these)
    m_framebuffer->AttachRenderBuffer(
        AttachmentTarget::DEPTH_STENCIL,
        AppState::Get().GetViewport()->GetWidth(),
        AppState::Get().GetViewport()->GetHeight()
    );
    
    // unbind to prevent accidental renders
    m_framebuffer->Unbind();

    // create mesh list
    std::vector<std::unique_ptr<Mesh>> meshes;
    meshes.push_back(std::make_unique<Mesh>(verts, indices));

    m_quad = std::make_unique<Model>(
        std::move(meshes),
        Transform()
    );

    m_quad_material = std::make_shared<Material>(
        "resources/shaders/03_AdvancedOpenGL/04_Framebuffer/framebuffer.vert",
        "resources/shaders/03_AdvancedOpenGL/04_Framebuffer/mirror.frag"
    );
    m_quad_material->AddTexture("screenTexture", m_framebuffer->GetRenderTarget(AttachmentTarget::COLOR0));
    m_quad->SetMaterialSlot(0, m_quad_material);

    ConstructScene();
}

void SceneRearViewMirror::OnUpdate(double delta_time)
{
    Renderer::Get().SetBackgroundColor(glm::vec4(0.1f, 0.1f, 0.1f, 1.0f));
}

void SceneRearViewMirror::OnRender()
{
    Camera& cam = AppState::Get().GetActiveCamera();

    glm::mat4 projection, model_view, mvp;
    projection = glm::perspective(
        glm::radians(cam.GetFov()),
        static_cast<float>(AppState::Get().GetViewport()->GetWidth()) / static_cast<float>(AppState::Get().GetViewport()->GetHeight()),
        AppState::Get().GetNearPlane(),
        AppState::Get().GetFarPlane()
    );

    m_framebuffer->Resize(
        AppState::Get().GetViewport()->GetWidth(),
        AppState::Get().GetViewport()->GetHeight()
    );

    // first pass
    m_framebuffer->Bind();
    Renderer::Get().Clear();
    Renderer::Get().SetDepthTest(true);

    cam.AddYaw(180.0f);
    for (auto& obj : m_objects)
    {
        model_view = cam.GetViewMatrix() * obj->GetModelMatrix();
        mvp = projection * model_view;

        for (auto& mesh : obj->GetMeshes()) {
            Material* material = obj->GetMaterialForMesh(mesh.get());
            if (material) {
                material->SetUniform("mvp", mvp);
            }
        }

        Renderer::Get().Draw(*obj);
    }

    // second pass
    AppState::Get().GetViewport()->Bind();
    Renderer::Get().Clear();

    cam.AddYaw(-180.0f);
    for (auto& obj : m_objects)
    {
        model_view = cam.GetViewMatrix() * obj->GetModelMatrix();
        mvp = projection * model_view;

        for (auto& mesh : obj->GetMeshes()) {
            Material* material = obj->GetMaterialForMesh(mesh.get());
            if (material) {
                material->SetUniform("mvp", mvp);
            }
        }
        Renderer::Get().Draw(*obj);
    }

    Renderer::Get().SetDepthTest(false);
    Renderer::Get().Draw(*m_quad);
}

void SceneRearViewMirror::OnImGuiRender() { }

void SceneRearViewMirror::ConstructScene()
{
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
}

REGISTER_SCENE(SceneRearViewMirror);