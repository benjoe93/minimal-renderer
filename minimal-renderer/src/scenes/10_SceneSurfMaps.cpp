#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "vendor/imgui/imgui.h"

#include "Renderer.h"
#include "Camera.h"
#include "IndexBuffer.h"
#include "VertexArray.h"
#include "VertexBuffer.h"
#include "Material.h"

#include "10_SceneSurfMaps.h"

#include "ResourceManager.h"
#include "SceneRegistry.h"

constexpr float k_vertices[] = {
    // Positions            // Normal               // uv
    // Front face (z = -0.5)
    -0.5f, -0.5f, -0.5f,     0.0f,  0.0f, -1.0f,    0.0f, 0.0f,
     0.5f, -0.5f, -0.5f,     0.0f,  0.0f, -1.0f,    1.0f, 0.0f,
     0.5f,  0.5f, -0.5f,     0.0f,  0.0f, -1.0f,    1.0f, 1.0f,
     0.5f,  0.5f, -0.5f,     0.0f,  0.0f, -1.0f,    1.0f, 1.0f,
    -0.5f,  0.5f, -0.5f,     0.0f,  0.0f, -1.0f,    0.0f, 1.0f,
    -0.5f, -0.5f, -0.5f,     0.0f,  0.0f, -1.0f,    0.0f, 0.0f,
    // Back face (z = 0.5)
    -0.5f, -0.5f,  0.5f,     0.0f,  0.0f, 1.0f,     0.0f, 0.0f,
     0.5f, -0.5f,  0.5f,     0.0f,  0.0f, 1.0f,     1.0f, 0.0f,
     0.5f,  0.5f,  0.5f,     0.0f,  0.0f, 1.0f,     1.0f, 1.0f,
     0.5f,  0.5f,  0.5f,     0.0f,  0.0f, 1.0f,     1.0f, 1.0f,
    -0.5f,  0.5f,  0.5f,     0.0f,  0.0f, 1.0f,     0.0f, 1.0f,
    -0.5f, -0.5f,  0.5f,     0.0f,  0.0f, 1.0f,     0.0f, 0.0f,
    // Left face (x = -0.5)
    -0.5f,  0.5f,  0.5f,    -1.0f,  0.0f,  0.0f,    1.0f, 0.0f,
    -0.5f,  0.5f, -0.5f,    -1.0f,  0.0f,  0.0f,    1.0f, 1.0f,
    -0.5f, -0.5f, -0.5f,    -1.0f,  0.0f,  0.0f,    0.0f, 1.0f,
    -0.5f, -0.5f, -0.5f,    -1.0f,  0.0f,  0.0f,    0.0f, 1.0f,
    -0.5f, -0.5f,  0.5f,    -1.0f,  0.0f,  0.0f,    0.0f, 0.0f,
    -0.5f,  0.5f,  0.5f,    -1.0f,  0.0f,  0.0f,    1.0f, 0.0f,
    // Right face (x = 0.5)
     0.5f,  0.5f,  0.5f,     1.0f,  0.0f,  0.0f,    1.0f, 0.0f,
     0.5f,  0.5f, -0.5f,     1.0f,  0.0f,  0.0f,    1.0f, 1.0f,
     0.5f, -0.5f, -0.5f,     1.0f,  0.0f,  0.0f,    0.0f, 1.0f,
     0.5f, -0.5f, -0.5f,     1.0f,  0.0f,  0.0f,    0.0f, 1.0f,
     0.5f, -0.5f,  0.5f,     1.0f,  0.0f,  0.0f,    0.0f, 0.0f,
     0.5f,  0.5f,  0.5f,     1.0f,  0.0f,  0.0f,    1.0f, 0.0f,
     // Bottom face (y = -0.5)
     -0.5f, -0.5f, -0.5f,    0.0f, -1.0f,  0.0f,    0.0f, 1.0f,
      0.5f, -0.5f, -0.5f,    0.0f, -1.0f,  0.0f,    1.0f, 1.0f,
      0.5f, -0.5f,  0.5f,    0.0f, -1.0f,  0.0f,    1.0f, 0.0f,
      0.5f, -0.5f,  0.5f,    0.0f, -1.0f,  0.0f,    1.0f, 0.0f,
     -0.5f, -0.5f,  0.5f,    0.0f, -1.0f,  0.0f,    0.0f, 0.0f,
     -0.5f, -0.5f, -0.5f,    0.0f, -1.0f,  0.0f,    0.0f, 1.0f,
     // Top face (y = 0.5)
     -0.5f,  0.5f, -0.5f,    0.0f,  1.0f,  0.0f,    0.0f, 1.0f,
      0.5f,  0.5f, -0.5f,    0.0f,  1.0f,  0.0f,    1.0f, 1.0f,
      0.5f,  0.5f,  0.5f,    0.0f,  1.0f,  0.0f,    1.0f, 0.0f,
      0.5f,  0.5f,  0.5f,    0.0f,  1.0f,  0.0f,    1.0f, 0.0f,
     -0.5f,  0.5f,  0.5f,    0.0f,  1.0f,  0.0f,    0.0f, 0.0f,
     -0.5f,  0.5f, -0.5f,    0.0f,  1.0f,  0.0f,    0.0f, 1.0f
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
constexpr size_t k_buffer_size = k_element_size * 8 * sizeof(float);

SceneSurfMaps::SceneSurfMaps()
    : Scene(StaticName())
{
    // geometry setup
    m_object_vao = std::make_unique<VertexArray>();
    m_object_vao->Bind();

    m_object_vbo = std::make_unique<VertexBuffer>(k_vertices, k_buffer_size);
    m_object_vbo->Bind();
    m_object_ebo = std::make_unique<IndexBuffer>(k_indices, k_element_size);
    m_object_ebo->Bind();

    m_object_vao->SetLayout(*m_object_vbo, 0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), nullptr);
    m_object_vao->SetLayout(*m_object_vbo, 1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), reinterpret_cast<void *>(3 * sizeof(float)));
    m_object_vao->SetLayout(*m_object_vbo, 2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), reinterpret_cast<void *>(6 * sizeof(float)));

    m_object_material = std::make_shared<Material>("resources/shaders/01_Lighting/02_SurfaceMaps/object.vert",
                                                 "resources/shaders/01_Lighting/02_SurfaceMaps/object.frag");
    m_object_material->AddTexture2D("resources/textures/container2.png", "material.diffuse", true);
    m_object_material->AddTexture2D("resources/textures/container2_specular.png", "material.specular", true);

    m_object_vao->Unbind();
    m_object_vbo->Unbind();
    m_object_ebo->Unbind();

    // light setup
    m_light_vao = std::make_unique<VertexArray>();
    m_light_vao->Bind();

    m_light_vbo = std::make_unique<VertexBuffer>(k_vertices, k_buffer_size);
    m_light_vbo->Bind();
    m_light_ebo = std::make_unique<IndexBuffer>(k_indices, k_element_size);
    m_light_ebo->Bind();

    m_light_vao->SetLayout(*m_light_vbo, 0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), nullptr);

    m_light_material = std::make_shared<Material>("resources/shaders/01_Lighting/02_SurfaceMaps/light.vert",
                                                "resources/shaders/01_Lighting/02_SurfaceMaps/light.frag");

    m_light_vao->Unbind();
    m_light_vbo->Unbind();
    m_light_ebo->Unbind();
}

void SceneSurfMaps::OnUpdate(double delta_time)
{
    Camera& cam = AppState::Get().GetActiveCamera();
    glm::vec3 cam_pos = cam.GetPosition();
    glm::mat4 projection = glm::perspective(glm::radians(cam.GetFov()), static_cast<float>(AppState::Get().GetViewport()->GetWidth()) / static_cast<float>(AppState::Get().GetViewport()->GetHeight()), 0.1f, 100.0f);

    // geometry update
    auto model = glm::mat4(1.0f);

    m_object_material->SetUniform("model", model);
    m_object_material->SetUniform("view", cam.GetViewMatrix());
    m_object_material->SetUniform("projection", projection);

    m_object_material->SetUniform("material.shininess", 32.f);

    m_object_material->SetUniform("u_viewPos", glm::vec3(cam_pos[0], cam_pos[1], cam_pos[2]));
    m_object_material->SetUniform("light.position", glm::vec3(m_light_position[0], m_light_position[1], m_light_position[2]));
    m_object_material->SetUniform("light.ambient", glm::vec3(0.2f, 0.2f, 0.2f));
    m_object_material->SetUniform("light.diffuse", glm::vec3(m_light_color[0], m_light_color[1], m_light_color[2]));
    m_object_material->SetUniform("light.specular", glm::vec3(1.0f, 1.0f, 1.0f));

    // light update
    auto light_transform = glm::mat4(1.0f);
    light_transform = glm::translate(light_transform, glm::vec3(m_light_position[0], m_light_position[1], m_light_position[2]));
    light_transform = glm::scale(light_transform, glm::vec3(0.1f, 0.1f, 0.1f));
    
    m_light_material->SetUniform("model", light_transform);
    m_light_material->SetUniform("view", cam.GetViewMatrix());
    m_light_material->SetUniform("projection", projection);

    m_light_material->SetUniform("u_lightColor", glm::vec3(m_light_color[0], m_light_color[1], m_light_color[2]));
}

void SceneSurfMaps::OnRender()
{
    // geometry rendering
    Renderer::Get().Draw(*m_object_vao, *m_object_ebo, m_object_material.get());

    // light rendering
    Renderer::Get().Draw(*m_light_vao, *m_light_ebo, m_light_material.get());
}

void SceneSurfMaps::OnImGuiRender()
{
    ImGui::Begin(m_name.c_str());
    ImGui::DragFloat3("Light Position", m_light_position, 0.1f, -10.f, 10.f, "%.1f");

    ImGui::Separator();

    ImGui::ColorEdit3("Light Color", m_light_color);
    ImGui::End();
}

REGISTER_SCENE(SceneSurfMaps);