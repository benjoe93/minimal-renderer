#pragma once
#include "../Scene.h"

class Renderer;
class VertexArray;
class VertexBuffer;
class IndexBuffer;

class SceneHelloTriangleIdx : public Scene
{
private:
    unsigned int m_vertex_shader;
    unsigned int m_fragment_shader;
    unsigned int m_shader_program;
    unsigned int m_vbo;
    unsigned int m_vao;
    unsigned int m_ebo;

public:
    SceneHelloTriangleIdx();

    static std::string StaticName() { return "02_TriangleIndex"; }

    void OnUpdate(double delta_time) override;
    void OnRender() override;
    void OnImGuiRender() override;
};
