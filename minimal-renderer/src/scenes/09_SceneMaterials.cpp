#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "vendor/imgui/imgui.h"

#include "Renderer.h"
#include "Camera.h"
#include "IndexBuffer.h"
#include "VertexArray.h"
#include "VertexBuffer.h"

#include "09_SceneMaterials.h"

#include "Material.h"
#include "ResourceManager.h"
#include "SceneRegistry.h"

constexpr float k_vertices[] = {
    // Positions            Normal
    // Front face (z = -0.5)
    -0.5f, -0.5f, -0.5f,     0.0f,  0.0f, -1.0f,
     0.5f, -0.5f, -0.5f,     0.0f,  0.0f, -1.0f,
     0.5f,  0.5f, -0.5f,     0.0f,  0.0f, -1.0f,
     0.5f,  0.5f, -0.5f,     0.0f,  0.0f, -1.0f,
    -0.5f,  0.5f, -0.5f,     0.0f,  0.0f, -1.0f,
    -0.5f, -0.5f, -0.5f,     0.0f,  0.0f, -1.0f,
    // Back face (z = 0.5)
    -0.5f, -0.5f,  0.5f,     0.0f,  0.0f, 1.0f,
     0.5f, -0.5f,  0.5f,     0.0f,  0.0f, 1.0f,
     0.5f,  0.5f,  0.5f,     0.0f,  0.0f, 1.0f,
     0.5f,  0.5f,  0.5f,     0.0f,  0.0f, 1.0f,
    -0.5f,  0.5f,  0.5f,     0.0f,  0.0f, 1.0f,
    -0.5f, -0.5f,  0.5f,     0.0f,  0.0f, 1.0f,
    // Left face (x = -0.5)
    -0.5f,  0.5f,  0.5f,    -1.0f,  0.0f,  0.0f,
    -0.5f,  0.5f, -0.5f,    -1.0f,  0.0f,  0.0f,
    -0.5f, -0.5f, -0.5f,    -1.0f,  0.0f,  0.0f,
    -0.5f, -0.5f, -0.5f,    -1.0f,  0.0f,  0.0f,
    -0.5f, -0.5f,  0.5f,    -1.0f,  0.0f,  0.0f,
    -0.5f,  0.5f,  0.5f,    -1.0f,  0.0f,  0.0f,
    // Right face (x = 0.5)
     0.5f,  0.5f,  0.5f,     1.0f,  0.0f,  0.0f,
     0.5f,  0.5f, -0.5f,     1.0f,  0.0f,  0.0f,
     0.5f, -0.5f, -0.5f,     1.0f,  0.0f,  0.0f,
     0.5f, -0.5f, -0.5f,     1.0f,  0.0f,  0.0f,
     0.5f, -0.5f,  0.5f,     1.0f,  0.0f,  0.0f,
     0.5f,  0.5f,  0.5f,     1.0f,  0.0f,  0.0f,
     // Bottom face (y = -0.5)
     -0.5f, -0.5f, -0.5f,     0.0f, -1.0f,  0.0f,
      0.5f, -0.5f, -0.5f,     0.0f, -1.0f,  0.0f,
      0.5f, -0.5f,  0.5f,     0.0f, -1.0f,  0.0f,
      0.5f, -0.5f,  0.5f,     0.0f, -1.0f,  0.0f,
     -0.5f, -0.5f,  0.5f,     0.0f, -1.0f,  0.0f,
     -0.5f, -0.5f, -0.5f,     0.0f, -1.0f,  0.0f,
     // Top face (y = 0.5)
     -0.5f,  0.5f, -0.5f,     0.0f,  1.0f,  0.0f,
      0.5f,  0.5f, -0.5f,     0.0f,  1.0f,  0.0f,
      0.5f,  0.5f,  0.5f,     0.0f,  1.0f,  0.0f,
      0.5f,  0.5f,  0.5f,     0.0f,  1.0f,  0.0f,
     -0.5f,  0.5f,  0.5f,     0.0f,  1.0f,  0.0f,
     -0.5f,  0.5f, -0.5f,     0.0f,  1.0f,  0.0f
};
constexpr unsigned int k_indices[] = {
    // Front face
     2,  1,  0,
     5,  4,  3,
     // Back face
      6,  7,  8,
      9, 10, 11,
      // Left face
      12, 13, 14,
      15, 16, 17,
      // Right face
      20, 19, 18,
      23, 22, 21,
      // Bottom face
      24, 25, 26,
      27, 28, 29,
      // Top face
      32, 31, 30,
      35, 34, 33
};
constexpr size_t k_element_size = 36;
constexpr size_t k_buffer_size = k_element_size * 6 * sizeof(float);

SceneMaterials::SceneMaterials()
    : Scene(StaticName())
{
    // geometry setup
    object_va = std::make_unique<VertexArray>();
    object_va->Bind();

    object_vb = std::make_unique<VertexBuffer>(k_vertices, k_buffer_size);
    object_vb->Bind();
    object_ib = std::make_unique<IndexBuffer>(k_indices, k_element_size);
    object_ib->Bind();

    object_va->SetLayout(*object_vb, 0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), nullptr);
    object_va->SetLayout(*object_vb, 1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));

    object_material = ResourceManager::Get().GetMaterial("object_material");
    if (!object_material) {
        object_material = ResourceManager::Get().CreateMaterial("object_material", "resources/shaders/01_Lighting/01_Materials/object.vert", "resources/shaders/01_Lighting/01_Materials/object.frag");
    }

    object_va->Unbind();
    object_vb->Unbind();
    object_ib->Unbind();

    // light setup
    light_va = std::make_unique<VertexArray>();
    light_va->Bind();

    light_vb = std::make_unique<VertexBuffer>(k_vertices, k_buffer_size);
    light_vb->Bind();
    light_ib = std::make_unique<IndexBuffer>(k_indices, k_element_size);
    light_ib->Bind();

    light_va->SetLayout(*light_vb, 0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);

    light_material = ResourceManager::Get().GetMaterial("light_material");
    if (!light_material) {
        light_material = ResourceManager::Get().CreateMaterial("light_material", "resources/shaders/01_Lighting/01_Materials/light.vert", "resources/shaders/01_Lighting/01_Materials/light.frag");
    }

    light_va->Unbind();
    light_vb->Unbind();
    light_ib->Unbind();
}

void SceneMaterials::OnRender()
{
    Camera& cam = AppState::Get().GetActiveCamera();
    glm::vec3 cam_pos = cam.GetPosition();

    // geometry rendering
    glm::mat4 projection = glm::perspective(
        glm::radians(
            cam.GetFov()),
            static_cast<float>(AppState::Get().GetViewport()->GetWidth()) / static_cast<float>(AppState::Get().GetViewport()->GetHeight()),
        0.1f,
        100.0f);
    auto model = glm::mat4(1.0f);
    //model = glm::translate(model, glm::vec3(-1.0f, 0.0f, 0.0f));
    glm::mat4 mvp_matrix = projection * cam.GetViewMatrix() * model;

    object_material->SetUniform("model", model);
    object_material->SetUniform("view", cam.GetViewMatrix());
    object_material->SetUniform("projection", projection);
    object_material->SetUniform("material.ambient", {1.0f, 0.5f, 0.31f});
    object_material->SetUniform("material.diffuse", {object_color[0], object_color[1], object_color[2]});
    object_material->SetUniform("material.specular", {0.5f, 0.5f, 0.5f});
    object_material->SetUniform("material.shininess", 32.f);
    object_material->SetUniform("u_viewPos", {cam_pos[0], cam_pos[1], cam_pos[2]});
    object_material->SetUniform("light.position", {light_position[0], light_position[1], light_position[2]});
    object_material->SetUniform("light.ambient", {0.2f, 0.2f, 0.2f});
    object_material->SetUniform("light.diffuse", {light_color[0], light_color[1], light_color[2]});
    object_material->SetUniform("light.specular", {1.0f, 1.0f, 1.0f});

    Renderer::Get().Draw(*object_va, *object_ib, object_material);

    // light rendering
    auto light_transform = glm::mat4(1.0f);
    light_transform = glm::translate(light_transform, glm::vec3(light_position[0], light_position[1], light_position[2]));
    light_material->SetUniform("model", light_transform);
    light_material->SetUniform("view", cam.GetViewMatrix());
    light_material->SetUniform("projection", projection);
    light_material->SetUniform("u_lightColor", {light_color[0], light_color[1], light_color[2]});

    Renderer::Get().Draw(*light_va, *light_ib, light_material);
}

void SceneMaterials::OnImGuiRender()
{
    ImGui::Begin(m_name.c_str());
    ImGui::DragFloat3("Light Position", light_position, 0.1f, -10.f, 10.f, "%.1f");

    ImGui::Separator();

    ImGui::ColorEdit3("Light Color", light_color);
    ImGui::ColorEdit3("Object Color", object_color);
    ImGui::End();
}

REGISTER_SCENE(SceneMaterials);