#pragma once
#include <memory>
#include <glm/glm.hpp>
#include "../Scene.h"

class Renderer;
class IndexBuffer;
class Texture2D;
class Material;
class VertexArray;
class VertexBuffer;

class SceneCube : public Scene
{
private:
    std::unique_ptr<VertexArray> m_vao;
    std::unique_ptr<VertexBuffer> m_vbo;
    std::unique_ptr<IndexBuffer> m_ebo;

    std::shared_ptr<Material> m_material;

    glm::vec3 m_location{ 0.0f, 0.0f, 0.0f };
    glm::vec3 m_rotation{ 0.0f, 0.0f, 0.0f };

public:
    SceneCube();

    static std::string StaticName() { return "06_Cube"; }

    void OnRender() override;
    void OnInspect() override;
};
