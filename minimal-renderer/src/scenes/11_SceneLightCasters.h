#pragma once
#include <memory>
#include <glm/glm.hpp>
#include "../Scene.h"
#include "Material.h"

class Renderer;
class VertexArray;
class VertexBuffer;
class IndexBuffer;

class SceneLightCasters: public Scene
{
private:
    std::unique_ptr<VertexArray>            m_object_vao;
    std::unique_ptr<VertexBuffer>           m_object_vbo;
    std::unique_ptr<IndexBuffer>            m_object_ebo;
    std::vector<std::shared_ptr<Material> > m_object_materials;

    std::unique_ptr<VertexArray>    m_light_vao;
    std::unique_ptr<VertexBuffer>   m_light_vbo;
    std::unique_ptr<IndexBuffer>    m_light_ebo;
    std::shared_ptr<Material> m_light_material;

    glm::vec3 m_object_color{ 1.0f, 0.5f, 0.31f };

    glm::vec3 m_light_color{ 1.0f, 1.0f, 1.0f };
    glm::vec3 m_light_position{ 1.2f, 1.0f, 2.0f };

public:
    SceneLightCasters();

    static std::string StaticName() { return "11_LightCasters"; }

    void OnUpdate(double delta_time) override;
    void OnRender() override;
    void OnInspect() override;
};
