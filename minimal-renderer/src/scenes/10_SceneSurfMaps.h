#pragma once
#include <memory>
#include <glm/glm.hpp>
#include "../Scene.h"
#include "Material.h"

class Renderer;
class VertexArray;
class VertexBuffer;
class IndexBuffer;

class SceneSurfMaps: public Scene
{
private:
    std::unique_ptr<VertexArray>    m_object_vao;
    std::unique_ptr<VertexBuffer>    m_object_vbo;
    std::unique_ptr<IndexBuffer>    m_object_ebo;
    std::shared_ptr<Material> m_object_material;

    std::unique_ptr<VertexArray>    m_light_vao;
    std::unique_ptr<VertexBuffer>    m_light_vbo;
    std::unique_ptr<IndexBuffer>    m_light_ebo;
    std::shared_ptr<Material> m_light_material;

    glm::vec3 m_light_color{ 1.0f, 1.0f, 1.0f };
    glm::vec3 m_light_position{ 1.2f, 1.0f, 2.0f };

public:
    SceneSurfMaps();

    static std::string StaticName() { return "10_SurfaceMaps"; }

    void OnUpdate(double delta_time) override;
    void OnRender() override;
    void OnInspect() override;
};
