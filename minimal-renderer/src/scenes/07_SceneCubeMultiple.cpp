#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "Renderer.h"
#include "Camera.h"
#include "IndexBuffer.h"
#include "VertexArray.h"
#include "VertexBuffer.h"

#include "07_SceneCubeMultiple.h"

#include "Material.h"
#include "ResourceManager.h"
#include "SceneRegistry.h"


constexpr float k_vertices[] = {
    // positions            // uvs        // colors
    -0.5f, -0.5f, -0.5f,    0.0f, 0.0f,   1.0f, 0.0f, 0.0f,
     0.5f, -0.5f, -0.5f,    1.0f, 0.0f,   1.0f, 0.0f, 0.0f,
     0.5f,  0.5f, -0.5f,    1.0f, 1.0f,   1.0f, 0.0f, 0.0f,
     0.5f,  0.5f, -0.5f,    1.0f, 1.0f,   1.0f, 0.0f, 0.0f,
    -0.5f,  0.5f, -0.5f,    0.0f, 1.0f,   1.0f, 0.0f, 0.0f,
    -0.5f, -0.5f, -0.5f,    0.0f, 0.0f,   1.0f, 0.0f, 0.0f,

    -0.5f, -0.5f,  0.5f,    0.0f, 0.0f,   1.0f, 0.0f, 0.0f,
     0.5f, -0.5f,  0.5f,    1.0f, 0.0f,   1.0f, 0.0f, 0.0f,
     0.5f,  0.5f,  0.5f,    1.0f, 1.0f,   1.0f, 0.0f, 0.0f,
     0.5f,  0.5f,  0.5f,    1.0f, 1.0f,   1.0f, 0.0f, 0.0f,
    -0.5f,  0.5f,  0.5f,    0.0f, 1.0f,   1.0f, 0.0f, 0.0f,
    -0.5f, -0.5f,  0.5f,    0.0f, 0.0f,   1.0f, 0.0f, 0.0f,

    -0.5f,  0.5f,  0.5f,    1.0f, 0.0f,   1.0f, 0.0f, 0.0f,
    -0.5f,  0.5f, -0.5f,    1.0f, 1.0f,   1.0f, 0.0f, 0.0f,
    -0.5f, -0.5f, -0.5f,    0.0f, 1.0f,   1.0f, 0.0f, 0.0f,
    -0.5f, -0.5f, -0.5f,    0.0f, 1.0f,   1.0f, 0.0f, 0.0f,
    -0.5f, -0.5f,  0.5f,    0.0f, 0.0f,   1.0f, 0.0f, 0.0f,
    -0.5f,  0.5f,  0.5f,    1.0f, 0.0f,   1.0f, 0.0f, 0.0f,

     0.5f,  0.5f,  0.5f,    1.0f, 0.0f,   1.0f, 0.0f, 0.0f,
     0.5f,  0.5f, -0.5f,    1.0f, 1.0f,   1.0f, 0.0f, 0.0f,
     0.5f, -0.5f, -0.5f,    0.0f, 1.0f,   1.0f, 0.0f, 0.0f,
     0.5f, -0.5f, -0.5f,    0.0f, 1.0f,   1.0f, 0.0f, 0.0f,
     0.5f, -0.5f,  0.5f,    0.0f, 0.0f,   1.0f, 0.0f, 0.0f,
     0.5f,  0.5f,  0.5f,    1.0f, 0.0f,   1.0f, 0.0f, 0.0f,

    -0.5f, -0.5f, -0.5f,    0.0f, 1.0f,   1.0f, 0.0f, 0.0f,
     0.5f, -0.5f, -0.5f,    1.0f, 1.0f,   1.0f, 0.0f, 0.0f,
     0.5f, -0.5f,  0.5f,    1.0f, 0.0f,   1.0f, 0.0f, 0.0f,
     0.5f, -0.5f,  0.5f,    1.0f, 0.0f,   1.0f, 0.0f, 0.0f,
    -0.5f, -0.5f,  0.5f,    0.0f, 0.0f,   1.0f, 0.0f, 0.0f,
    -0.5f, -0.5f, -0.5f,    0.0f, 1.0f,   1.0f, 0.0f, 0.0f,

    -0.5f,  0.5f, -0.5f,    0.0f, 1.0f,   1.0f, 0.0f, 0.0f,
     0.5f,  0.5f, -0.5f,    1.0f, 1.0f,   1.0f, 0.0f, 0.0f,
     0.5f,  0.5f,  0.5f,    1.0f, 0.0f,   1.0f, 0.0f, 0.0f,
     0.5f,  0.5f,  0.5f,    1.0f, 0.0f,   1.0f, 0.0f, 0.0f,
    -0.5f,  0.5f,  0.5f,    0.0f, 0.0f,   1.0f, 0.0f, 0.0f,
    -0.5f,  0.5f, -0.5f,    0.0f, 1.0f,   1.0f, 0.0f, 0.0f
};
constexpr unsigned int k_indices[] = {
     2,  1,  0, // back
     5,  4,  3,
     6,  7,  8, // front
     9, 10, 11,
    12, 13, 14, // left
    15, 16, 17,
    20, 19, 18, // right
    23, 22, 21,
    24, 25, 26, // bottom
    27, 28, 29,
    32, 31, 30, // top
    35, 34, 33
};
constexpr glm::vec3 k_cube_positions[] = {
    glm::vec3(0.0f,  0.0f,  0.0f),
    glm::vec3(2.0f,  5.0f, -15.0f),
    glm::vec3(-1.5f, -2.2f, -2.5f),
    glm::vec3(-3.8f, -2.0f, -12.3f),
    glm::vec3(2.4f, -0.4f, -3.5f),
    glm::vec3(-1.7f,  3.0f, -7.5f),
    glm::vec3(1.3f, -2.0f, -2.5f),
    glm::vec3(1.5f,  2.0f, -2.5f),
    glm::vec3(1.5f,  0.2f, -1.5f),
    glm::vec3(-1.3f,  1.0f, -1.5f)
};

SceneCubeMultiple::SceneCubeMultiple()
    : Scene(StaticName())
{
    // Set scene background color
    Renderer::Get().SetBackgroundColor({ 0.2f, 0.3f, 0.3f, 1.0f });

    // material setup
    m_material = std::make_shared<Material>("resources/shaders/00_GettingStarted/default.vert",
                                          "resources/shaders/00_GettingStarted/default.frag");
    m_material->AddTexture2D("resources/textures/container.jpg", "texture_1");
    m_material->AddTexture2D("resources/textures/awesomeface.png", "texture_2");

    // geometry setup
    m_vao = std::make_unique<VertexArray>();
    m_vao->Bind();

    unsigned int size = 36 * 8 * sizeof(float);
    m_vbo = std::make_unique<VertexBuffer>(k_vertices, size);
    m_vbo->Bind();
    m_ebo = std::make_unique<IndexBuffer>(k_indices, 36);

    m_vao->SetLayout(*m_vbo, 0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), nullptr);                                // vertex position
    m_vao->SetLayout(*m_vbo, 1, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), reinterpret_cast<void *>(3 * sizeof(float)));  // uv coords
    m_vao->SetLayout(*m_vbo, 2, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), reinterpret_cast<void *>(5 * sizeof(float)));  // vertex color

    m_vbo->Unbind();
    m_vao->Unbind();
}

void SceneCubeMultiple::OnRender()
{
    // Projection matrix
    const glm::mat4 projection = glm::perspective(
        glm::radians(AppState::Get().GetActiveCamera().GetFov()),
        static_cast<float>(AppState::Get().GetViewport()->GetWidth()) / static_cast<float>(AppState::Get().GetViewport()->GetHeight()),
        0.1f,
        100.0f);

    // Model matrix
    for (unsigned char i = 0; i < 10; i++)
    {
        auto model = glm::mat4(1.0f);
        model = glm::translate(model, k_cube_positions[i]);
        // set rotation
        const float rotation = i * 20.0f;
        model = glm::rotate(model, glm::radians(rotation), glm::vec3(1.0f, 0.3f, 0.5f));

        m_material->SetUniform("model", model);
        m_material->SetUniform("view", AppState::Get().GetActiveCamera().GetViewMatrix());
        m_material->SetUniform("projection", projection);

        // draw first triangle
        Renderer::Get().Draw(*m_vao, *m_ebo , m_material.get());
    }
}

REGISTER_SCENE(SceneCubeMultiple);