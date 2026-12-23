#pragma once
#include <memory>
#include "../Scene.h"

class Renderer;
class VertexArray;
class VertexBuffer;
class IndexBuffer;
class Shader;

class SceneTextures : public Scene
{
private:
    std::unique_ptr<Shader> m_shader;
    unsigned int m_vbo;
    unsigned int m_vao;
    unsigned int m_ebo;

    unsigned int m_tex1, m_tex2;

public:
    SceneTextures();

    static std::string StaticName() { return "03_Textures"; }

    void OnUpdate(double delta_time) override;
    void OnRender() override;
    void OnImGuiRender() override;
};
