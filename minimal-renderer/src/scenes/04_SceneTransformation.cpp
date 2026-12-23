#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "vendor/imgui/imgui.h"

#include "Renderer.h"
#include "IndexBuffer.h"
#include "VertexArray.h"
#include "VertexBuffer.h"
#include "Material.h"
#include "Model.h"

#include "04_SceneTransformation.h"

#include "ResourceManager.h"
#include "SceneRegistry.h"

static float vertices[] = {
    // positions          // uvs        // colors           
     0.5f,  0.5f, 0.0f,   1.0f, 1.0f,   1.0f, 0.0f, 0.0f,   // top right
     0.5f, -0.5f, 0.0f,   1.0f, 0.0f,   0.0f, 1.0f, 0.0f,   // bottom right
    -0.5f, -0.5f, 0.0f,   0.0f, 0.0f,   0.0f, 0.0f, 1.0f,   // bottom left
    -0.5f,  0.5f, 0.0f,   0.0f, 1.0f,   1.0f, 1.0f, 0.0f    // top left 
};
static unsigned int indices[] = {
    3, 1, 0,  // first Triangle
    3, 2, 1   // second Triangle
};

SceneTransform::SceneTransform()
    : Scene(StaticName())
{
    m_material = std::make_shared<Material>("resources/shaders/00_GettingStarted/transform.vert",
                                          "resources/shaders/00_GettingStarted/texture_loading.frag");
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

    m_vao->SetLayout(*m_vbo, 0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), nullptr);                                 // vertex position
    m_vao->SetLayout(*m_vbo, 1, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), reinterpret_cast<void *>(3 * sizeof(float)));   // uv coords
    m_vao->SetLayout(*m_vbo, 2, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), reinterpret_cast<void *>(5 * sizeof(float)));   // vertex color

    m_vbo->Unbind();
    m_vao->Unbind();
}

void SceneTransform::OnUpdate(double delta_time)
{}

void SceneTransform::OnRender()
{
    // clean new frame
    Renderer::Get().SetBackgroundColor(glm::vec4(0.2f, 0.3f, 0.3f, 1.0f));
    Renderer::Get().Clear(GL_COLOR_BUFFER_BIT);

    // transform
    auto trans = glm::mat4(1.0f);
    trans = glm::translate(trans, glm::vec3(m_location[0], m_location[1], 0.0f));
    trans = glm::rotate(trans, glm::radians(m_angle), glm::vec3(0.0f, 0.0f, 1.0f));

    // draw
    m_material->SetUniform("transform", trans);
    Renderer::Get().Draw(*m_vao, *m_ebo, m_material.get());
}

void SceneTransform::OnImGuiRender()
{
    ImGui::Begin(m_name.c_str());
    ImGui::DragFloat2("Location", m_location, 0.01f, -1.0f, 1.0f, "%.2f");
    ImGui::DragFloat("Rotation", &m_angle, 0.1f, -720.0f, 720.0f, "%.1f");
    ImGui::End();
}

REGISTER_SCENE(SceneTransform);