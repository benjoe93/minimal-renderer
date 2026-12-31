#pragma once
#include <memory>
#include <glm/glm.hpp>
#include "../Scene.h"

class Renderer;
class VertexArray;
class VertexBuffer;
class IndexBuffer;
class Material;

class SceneCoordinateSystem: public Scene
{
private:
    std::shared_ptr<Material> m_material;

    std::unique_ptr<VertexArray>  m_vao;
    std::unique_ptr<VertexBuffer> m_vbo;
    std::unique_ptr<IndexBuffer>  m_ebo;

    glm::vec3 m_location{ 0.0f, 0.0f, 0.0f };
    glm::vec3 m_rotation{ 0.0f, 0.0f, 0.0f };

public:
    SceneCoordinateSystem();

    static std::string StaticName() { return "05_CoordinateSystem"; }

    void OnUpdate(double delta_time) override;
    void OnRender() override;
    void OnInspect() override;
};
