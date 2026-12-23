#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "vendor/imgui/imgui.h"

#include "Renderer.h"
#include "Camera.h"
#include "IndexBuffer.h"
#include "VertexArray.h"
#include "VertexBuffer.h"
#include "Texture.h"
#include "Material.h"

#include "11_SceneLightCasters.h"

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

SceneLightCasters::SceneLightCasters()
    : Scene(StaticName())
{
    //                            geometry setup
    m_object_vao = std::make_unique<VertexArray>();
    m_object_vao->Bind();

    m_object_vbo = std::make_unique<VertexBuffer>(k_vertices, k_buffer_size);
    m_object_vbo->Bind();
    m_object_ebo = std::make_unique<IndexBuffer>(k_indices, k_element_size);
    m_object_ebo->Bind();

    m_object_vao->SetLayout(*m_object_vbo, 0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), nullptr);
    m_object_vao->SetLayout(*m_object_vbo, 1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), reinterpret_cast<void *>(3 * sizeof(float)));
    m_object_vao->SetLayout(*m_object_vbo, 2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), reinterpret_cast<void *>(6 * sizeof(float)));

    m_object_materials.clear();
    for (int i = 0; i < 10; i++)
    {
        auto current_mat = std::make_shared<Material>("resources/shaders/01_Lighting/03_LightCasters/object.vert",
                                                      "resources/shaders/01_Lighting/03_LightCasters/object.frag");
        current_mat->AddTexture2D("resources/textures/container2.png", "material.diffuse", true);
        current_mat->AddTexture2D("resources/textures/container2_specular.png", "material.specular", true);

        m_object_materials.push_back(current_mat);
    }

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

    m_light_material = std::make_shared<Material>("resources/shaders/01_Lighting/03_LightCasters/light.vert",
                                                "resources/shaders/01_Lighting/03_LightCasters/light.frag");


    m_light_vao->Unbind();
    m_light_vbo->Unbind();
    m_light_ebo->Unbind();
}

void SceneLightCasters::OnUpdate(double delta_time)
{

    Camera& cam = AppState::Get().GetActiveCamera();
    glm::vec3 cam_pos = cam.GetPosition();

    glm::mat4 projection, model, model_view, mvp;
    projection = glm::perspective(glm::radians(cam.GetFov()), static_cast<float>(AppState::Get().GetViewport()->GetWidth()) / static_cast<float>(AppState::Get().GetViewport()->GetHeight()), 0.1f, 100.0f);

    // geometry update
    // directional light
    /*
    for (int i = 0; i < 10; i++)
    {
        model = glm::mat4(1.0f);
        model = glm::translate(model, k_cube_positions[i]);
        float angle = 20.0f * i;
        model = glm::rotate(model, glm::radians(angle), glm::vec3(1.0f, 0.3f, 0.5f));

        model_view = cam->GetViewMatrix() * model;
        mvp = projection * model_view;

        object_materials[i]->SetUniform("model", model);
        object_materials[i]->SetUniform("mvp", mvp);

        object_materials[i]->SetUniform("material.shininess", 32.f);

        object_materials[i]->SetUniform("u_viewPos", glm::vec3(cam_pos[0], cam_pos[1], cam_pos[2]));
        object_materials[i]->SetUniform("light.direction", glm::vec3(-light_position[0], -light_position[1], -light_position[2])); // Directon is need to be flipped to get the direction from the fragment to the light
        object_materials[i]->SetUniform("light.ambient", glm::vec3(0.2f, 0.2f, 0.2f));
        object_materials[i]->SetUniform("light.diffuse", glm::vec3(light_color[0], light_color[1], light_color[2]));
        object_materials[i]->SetUniform("light.specular", glm::vec3(1.0f, 1.0f, 1.0f));
        object_materials[i]->SetUniform("light.constant", 1.0f);
        object_materials[i]->SetUniform("light.linear", 0.09f);
        object_materials[i]->SetUniform("light.quadratic", 0.032f);

    }
    */

    // point light
    /*
    for (int i = 0; i < 10; i++)
    {
        model = glm::mat4(1.0f);
        model = glm::translate(model, k_cube_positions[i]);
        float angle = 20.0f * i;
        model = glm::rotate(model, glm::radians(angle), glm::vec3(1.0f, 0.3f, 0.5f));

        model_view = cam->GetViewMatrix() * model;
        mvp = projection * model_view;

        object_materials[i]->SetUniform("model", model);
        object_materials[i]->SetUniform("mvp", mvp);

        object_materials[i]->SetUniform("material.shininess", 32.f);

        object_materials[i]->SetUniform("u_viewPos", glm::vec3(cam_pos[0], cam_pos[1], cam_pos[2]));
        object_materials[i]->SetUniform("light.position", glm::vec3(light_position[0], light_position[1], light_position[2]));
        object_materials[i]->SetUniform("light.ambient", glm::vec3(0.2f, 0.2f, 0.2f));
        object_materials[i]->SetUniform("light.diffuse", glm::vec3(light_color[0], light_color[1], light_color[2]));
        object_materials[i]->SetUniform("light.specular", glm::vec3(1.0f, 1.0f, 1.0f));
        object_materials[i]->SetUniform("light.constant", 1.0f);
        object_materials[i]->SetUniform("light.linear", 0.09f);
        object_materials[i]->SetUniform("light.quadratic", 0.032f);

    }
    */

    // spotlight
    for (int i = 0; i < 10; i++)
    {
        model = glm::mat4(1.0f);
        model = glm::translate(model, k_cube_positions[i]);
        float angle = 20.0f * i;
        model = glm::rotate(model, glm::radians(angle), glm::vec3(1.0f, 0.3f, 0.5f));

        model_view = cam.GetViewMatrix() * model;
        mvp = projection * model_view;

        m_object_materials[i]->SetUniform("model", model);
        m_object_materials[i]->SetUniform("mvp", mvp);

        m_object_materials[i]->SetUniform("material.shininess", 32.f);

        m_object_materials[i]->SetUniform("u_viewPos", glm::vec3(cam_pos[0], cam_pos[1], cam_pos[2]));

        m_object_materials[i]->SetUniform("light.position", cam_pos);
        m_object_materials[i]->SetUniform("light.direction", cam.GetDirection());
        m_object_materials[i]->SetUniform("light.cut_off", glm::cos(glm::radians(12.5f))); // sending cosine for perf reasons | cos(light_angle) == dot(light_dir, spot_dir)
        m_object_materials[i]->SetUniform("light.outer_cut_off", glm::cos(glm::radians(17.5f))); // sending cosine for perf reasons | cos(light_angle) == dot(light_dir, spot_dir)

        m_object_materials[i]->SetUniform("light.ambient", glm::vec3(0.2f, 0.2f, 0.2f));
        m_object_materials[i]->SetUniform("light.diffuse", glm::vec3(m_light_color[0], m_light_color[1], m_light_color[2]));
        m_object_materials[i]->SetUniform("light.specular", glm::vec3(1.0f, 1.0f, 1.0f));
        m_object_materials[i]->SetUniform("light.constant", 1.0f);
        m_object_materials[i]->SetUniform("light.linear", 0.09f);
        m_object_materials[i]->SetUniform("light.quadratic", 0.032f);

    }

    // light update
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(m_light_position[0], m_light_position[1], m_light_position[2]));
    model = glm::scale(model, glm::vec3(0.1f, 0.1f, 0.1f));

    model_view = cam.GetViewMatrix() * model;
    mvp = projection * model_view;
    
    m_light_material->SetUniform("mvp", mvp);

    m_light_material->SetUniform("u_lightColor", glm::vec3(m_light_color[0], m_light_color[1], m_light_color[2]));
}

void SceneLightCasters::OnRender()
{

    // geometry rendering
    for (int i = 0; i < 10; i++)
    {
        Renderer::Get().Draw(*m_object_vao, *m_object_ebo, m_object_materials[i].get());
    }

    // light rendering
    Renderer::Get().Draw(*m_light_vao, *m_light_ebo, m_light_material.get());
}

void SceneLightCasters::OnImGuiRender()
{
    ImGui::Begin(m_name.c_str());
    ImGui::SliderFloat3("Light Position", m_light_position, -10.f, 10.f);

    ImGui::Separator();

    ImGui::ColorEdit3("Light Color", m_light_color);
    ImGui::ColorEdit3("Object Color", m_object_color);
    ImGui::End();
}

REGISTER_SCENE(SceneLightCasters);