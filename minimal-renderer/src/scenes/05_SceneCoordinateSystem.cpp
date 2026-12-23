#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "vendor/imgui/imgui.h"

#include "Renderer.h"
#include "IndexBuffer.h"
#include "VertexArray.h"
#include "VertexBuffer.h"
#include "Texture.h"
#include "Material.h"
#include "Mesh.h"
#include "Model.h"

#include "05_SceneCoordinateSystem.h"

#include "ResourceManager.h"
#include "SceneRegistry.h"


static float vertices[] = {
    // positions          // uvs        // colors           
     0.5f,  0.5f, 0.0f,   1.0f, 1.0f,   1.0f, 0.0f, 0.0f,   // top right
     0.5f, -0.5f, 0.0f,   1.0f, 0.0f,   0.0f, 1.0f, 0.0f,   // bottom right
    -0.5f, -0.5f, 0.0f,   0.0f, 0.0f,   0.0f, 0.0f, 1.0f,   // bottom left
    -0.5f,  0.5f, 0.0f,   0.0f, 1.0f,   1.0f, 1.0f, 0.0f    // top left 
};
static unsigned int indices[] = {  // note that we start from 0!
    3, 1, 0,  // first Triangle
    3, 2, 1   // second Triangle
};

SceneCoordinateSystem::SceneCoordinateSystem()
    : Scene(StaticName())
{
    // material setup
    m_material = std::make_shared<Material>("resources/shaders/00_GettingStarted/default.vert",
                                          "resources/shaders/00_GettingStarted/default.frag");
    m_material->AddTexture2D("resources/textures/container.jpg", "texture1", true);
    m_material->AddTexture2D("resources/textures/awesomeface.png", "texture2", true);

    // geometry setup
    // vertex array object
    m_vao = std::make_unique<VertexArray>();
    m_vao->Bind();

    // vertex buffer object
    m_vbo = std::make_unique <VertexBuffer>(vertices, 4 * 8 * sizeof(float));
    m_vbo->Bind();

    // element buffer object
    m_ebo = std::make_unique<IndexBuffer>(indices, 6);
    m_ebo->Bind();

    m_vao->SetLayout(*m_vbo, 0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), nullptr);                                // vertex position
    m_vao->SetLayout(*m_vbo, 1, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), reinterpret_cast<void *>(3 * sizeof(float)));  // uv coords
    m_vao->SetLayout(*m_vbo, 2, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), reinterpret_cast<void *>(5 * sizeof(float)));  // vertex color

    m_vbo->Unbind();
    m_vao->Unbind();
}

void SceneCoordinateSystem::OnUpdate(double delta_time)
{}

void SceneCoordinateSystem::OnRender()
{
    Renderer::Get().SetBackgroundColor(glm::vec4(0.2f, 0.3f, 0.3f, 1.0f));
    Renderer::Get().Clear(GL_COLOR_BUFFER_BIT);

    // Projection matrix
    const auto& renderer = Renderer::Get();
    const float aspect = static_cast<float>(AppState::Get().GetViewport()->GetWidth()) / static_cast<float>(AppState::Get().GetViewport()->GetHeight());
    const glm::mat4 projection = glm::perspective(glm::radians(45.0f), aspect, AppState::Get().GetNearPlane(), AppState::Get().GetFarPlane());

    // View matrix
    auto view = glm::mat4(1.0f);
    view = glm::translate(view, glm::vec3(0.0f, 0.0f, -3.0f));

    // Model matrix
    auto model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(m_location[0], m_location[1], m_location[2]));
    model = glm::rotate(model, glm::radians(m_rotation[0]), glm::vec3(1.0f, 0.0f, 0.0f));
    model = glm::rotate(model, glm::radians(m_rotation[1]), glm::vec3(0.0f, 1.0f, 0.0f));
    model = glm::rotate(model, glm::radians(m_rotation[2]), glm::vec3(0.0f, 0.0f, 1.0f));

    m_material->SetUniform("model", model);
    m_material->SetUniform("view", view);
    m_material->SetUniform("projection", projection);
    Renderer::Get().Draw(*m_vao, *m_ebo, m_material.get());
}

void SceneCoordinateSystem::OnImGuiRender()
{
    ImGui::Begin(m_name.c_str());
    ImGui::DragFloat3("Location", m_location, 0.01f, -1.0f, 1.0f, "%.2f");
    ImGui::DragFloat3("Rotation", m_rotation, 0.1f, -720.0f, 720.0f, "%.1f");
    ImGui::End();
}

REGISTER_SCENE(SceneCoordinateSystem);