#pragma once
#include <memory>
#include "../Scene.h"

class Renderer;
class VertexArray;
class VertexBuffer;
class IndexBuffer;
class Material;

class SceneTransform : public Scene
{
private:
    std::shared_ptr<Material> m_material;

    std::unique_ptr<VertexArray>  m_vao;
    std::unique_ptr<VertexBuffer> m_vbo;
    std::unique_ptr<IndexBuffer>  m_ebo;

    float m_location[2] = {0.0f, 0.0f};
    float m_angle = 45.0f;

public:
    SceneTransform();

    static std::string StaticName() { return "04_Transform"; }

    void OnUpdate(double delta_time) override;
    void OnRender() override;
    void OnImGuiRender() override;
};
