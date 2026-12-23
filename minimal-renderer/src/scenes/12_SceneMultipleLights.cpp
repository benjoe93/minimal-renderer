#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "vendor/imgui/imgui.h"

#include "LightDirectional.h"
#include "LightPoint.h"

#include "Renderer.h"
#include "Camera.h"
#include "IndexBuffer.h"
#include "VertexArray.h"
#include "VertexBuffer.h"
#include "Material.h"

#include "12_SceneMultipleLights.h"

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
constexpr glm::vec3 k_point_light_pos[] = {
    glm::vec3(0.7f,  0.2f,  2.0f),
    glm::vec3(2.3f, -3.3f, -4.0f),
    glm::vec3(-4.0f,  2.0f, -12.0f),
    glm::vec3(0.0f,  0.0f, -3.0f)
};
constexpr glm::vec3 k_point_light_col[] = {
    glm::vec3(1.0f, 0.0f, 0.0f),
    glm::vec3(0.0f, 1.0f, 0.0f),
    glm::vec3(0.0f, 0.0f, 1.0f),
    glm::vec3(1.0f, 1.0f, 0.0f)
};

SceneMultipleLights::SceneMultipleLights()
    : Scene(StaticName())
{
    Camera& camera = AppState::Get().GetActiveCamera();

    // light setup  //
    m_directional_light = std::make_unique<DirectionalLight>(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, -1.0f, 0.0f), glm::vec3(0.2f), glm::vec3(1.0f), glm::vec3(1.0f));

    for (int ptl_id = 0; ptl_id < 4; ptl_id++)
    {
        glm::vec3 color = k_point_light_col[ptl_id];
        glm::vec3 position = k_point_light_pos[ptl_id];

        m_point_lights.push_back(std::make_unique<PointLight>(position, color * 0.2f , color, color));
        m_ptl_data.push_back(LightData({ position[0], position[1], position[2] }, { color[0], color[1], color[2] }));
    }

    m_spot_light = std::make_unique<SpotLight>(camera.GetPosition(), camera.GetDirection(), 25.0f, 30.0f, glm::vec3(0.2f), glm::vec3(1.0f), glm::vec3(1.0f));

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

    for (int mat_id = 0; mat_id < 10; mat_id++)
    {
        auto current_mat = std::make_shared<Material>("resources/shaders/01_Lighting/04_MultipleLights/object.vert",
                                                      "resources/shaders/01_Lighting/04_MultipleLights/object.frag");
        current_mat->AddTexture2D("resources/textures/container2.png", "material.diffuse", true);
        current_mat->AddTexture2D("resources/textures/container2_specular.png", "material.specular", true);
        m_object_materials.push_back(current_mat);
    }

    m_object_vao->Unbind();
    m_object_vbo->Unbind();
    m_object_ebo->Unbind();
}

void SceneMultipleLights::OnUpdate(double delta_time)
{
    Camera& cam = AppState::Get().GetActiveCamera();
    glm::vec3 cam_pos = cam.GetPosition();

    glm::mat4 projection, model, model_view, mvp;
    projection = glm::perspective(glm::radians(cam.GetFov()), static_cast<float>(AppState::Get().GetViewport()->GetWidth()) / static_cast<float>(AppState::Get().GetViewport()->GetHeight()), 0.1f, 100.0f);

    
    //directional light //
    m_directional_light->SetDirection(glm::vec3(m_dir_light_direction[0], m_dir_light_direction[1], m_dir_light_direction[2]));
    m_directional_light->Update(projection, cam.GetViewMatrix());

    // point light  //
    for (int ptl_id = 0; ptl_id < m_point_lights.size(); ptl_id++)
    {
        m_point_lights[ptl_id]->SetPosition(glm::vec3(m_ptl_data[ptl_id].position[0], m_ptl_data[ptl_id].position[1], m_ptl_data[ptl_id].position[2]));
        m_point_lights[ptl_id]->SetAmbient (glm::vec3(m_ptl_data[ptl_id].color[0] * 0.2f, m_ptl_data[ptl_id].color[1] * 0.2f, m_ptl_data[ptl_id].color[2] * 0.2f));
        m_point_lights[ptl_id]->SetDiffuse (glm::vec3(m_ptl_data[ptl_id].color[0], m_ptl_data[ptl_id].color[1], m_ptl_data[ptl_id].color[2]));
        m_point_lights[ptl_id]->SetSpecular(glm::vec3(m_ptl_data[ptl_id].color[0], m_ptl_data[ptl_id].color[1], m_ptl_data[ptl_id].color[2]));

        m_point_lights[ptl_id]->Update(projection, cam.GetViewMatrix());
    }

    //  spotlight   //
    m_spot_light->SetPosition(cam_pos);
    m_spot_light->SetDirection(cam.GetDirection());
    m_spot_light->Update(projection, cam.GetViewMatrix());

    //  geometry    //
    for (int obj_id = 0; obj_id < 10; obj_id++)
    {
        model = glm::mat4(1.0f);
        model = glm::translate(model, k_cube_positions[obj_id]);
        float angle = 20.0f * obj_id;
        model = glm::rotate(model, glm::radians(angle), glm::vec3(1.0f, 0.3f, 0.5f));

        model_view = cam.GetViewMatrix() * model;
        mvp = projection * model_view;

        m_object_materials[obj_id]->SetUniform("model", model);
        m_object_materials[obj_id]->SetUniform("mvp", mvp);
        m_object_materials[obj_id]->SetUniform("material.shininess", 32.f);
        m_object_materials[obj_id]->SetUniform("u_viewPos", glm::vec3(cam_pos[0], cam_pos[1], cam_pos[2]));

        // light data
        m_object_materials[obj_id]->SetUniform("dir_light.direction", m_directional_light->GetDirection());
        m_object_materials[obj_id]->SetUniform("dir_light.ambient", m_directional_light->GetAmbient());
        m_object_materials[obj_id]->SetUniform("dir_light.diffuse", m_directional_light->GetDiffuse());
        m_object_materials[obj_id]->SetUniform("dir_light.specular", m_directional_light->GetSpecular());

        for (int ptl_id = 0; ptl_id < m_point_lights.size(); ptl_id++)
        {
            std::string current_light = "point_lights[" + std::to_string(ptl_id) + "].";

            m_object_materials[obj_id]->SetUniform(current_light + "position",    m_point_lights[ptl_id]->GetPosition());
            m_object_materials[obj_id]->SetUniform(current_light + "constant",    m_point_lights[ptl_id]->GetConstant());
            m_object_materials[obj_id]->SetUniform(current_light + "linear",      m_point_lights[ptl_id]->GetLinear());
            m_object_materials[obj_id]->SetUniform(current_light + "quadratic",   m_point_lights[ptl_id]->GetQuadratic());
            m_object_materials[obj_id]->SetUniform(current_light + "ambient",     m_point_lights[ptl_id]->GetAmbient());
            m_object_materials[obj_id]->SetUniform(current_light + "diffuse",     m_point_lights[ptl_id]->GetDiffuse());
            m_object_materials[obj_id]->SetUniform(current_light + "specular",    m_point_lights[ptl_id]->GetSpecular());
        }

        m_object_materials[obj_id]->SetUniform("spot_light.position",         m_spot_light->GetPosition());
        m_object_materials[obj_id]->SetUniform("spot_light.direction",        m_spot_light->GetDirection());
        m_object_materials[obj_id]->SetUniform("spot_light.ambient",          m_spot_light->GetAmbient());
        m_object_materials[obj_id]->SetUniform("spot_light.diffuse",          m_spot_light->GetDiffuse());
        m_object_materials[obj_id]->SetUniform("spot_light.specular",         m_spot_light->GetSpecular());
        m_object_materials[obj_id]->SetUniform("spot_light.constant",         m_spot_light->GetConstant());
        m_object_materials[obj_id]->SetUniform("spot_light.linear",           m_spot_light->GetLinear());
        m_object_materials[obj_id]->SetUniform("spot_light.quadratic",        m_spot_light->GetQuadratic());
        m_object_materials[obj_id]->SetUniform("spot_light.cut_off",          glm::cos(glm::radians(m_spot_light->GetInnerAngle()/2)));
        m_object_materials[obj_id]->SetUniform("spot_light.outer_cut_off",    glm::cos(glm::radians(m_spot_light->GetOuterAngle()/2)));
    }
}

void SceneMultipleLights::OnRender()
{
    Renderer::Get().SetBackgroundColor(glm::vec4(m_background_color[0], m_background_color[1], m_background_color[2], 1.0));

    // light rendering//
    Renderer::Get().Draw(m_directional_light->GetVertArray(), m_directional_light->GetIndexBuffer(), m_directional_light->GetMaterial());

    for (const auto & point_light : m_point_lights)
    {
        Renderer::Get().Draw(point_light->GetVertArray(), point_light->GetIndexBuffer(), point_light->GetMaterial());
    }

    Renderer::Get().Draw(m_spot_light->GetVertArray(), m_spot_light->GetIndexBuffer(), m_spot_light->GetMaterial());

    // geometry rendering
    for (int obj_id = 0; obj_id < 10; obj_id++)
    {
        Renderer::Get().Draw(*m_object_vao, *m_object_ebo, m_object_materials[obj_id].get());
    }
}

void SceneMultipleLights::OnImGuiRender()
{
    ImGui::Begin(m_name.c_str());
    ImGui::ColorEdit3("Background", m_background_color);
    ImGui::Separator();
    ImGui::Text("Sun");
    ImGui::SliderFloat3("Dir", m_dir_light_direction, -1.0f, 1.0f, "%.2f");
    ImGui::Separator();

    for (int i = 0; i < m_ptl_data.size(); i++)
    {
        std::string name = "Point Light " + std::to_string(i);
        std::string pos_id = "##Position" + std::to_string(i);
        std::string col_id = "##Color" + std::to_string(i);
        ImGui::Text(name.c_str());
        ImGui::SliderFloat3(pos_id.c_str(), m_ptl_data[i].position, -12.0f, 12.0f, "%.2f");
        ImGui::ColorEdit3(col_id.c_str(), m_ptl_data[i].color);
        ImGui::Separator();
    }
    ImGui::End();
}

REGISTER_SCENE(SceneMultipleLights);