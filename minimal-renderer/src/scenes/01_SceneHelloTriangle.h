#pragma once
#include "../Scene.h"

class Renderer;
class VertexArray;
class VertexBuffer;
class IndexBuffer;

class SceneHelloTriangle : public Scene
{
    private:
        unsigned int m_vertex_shader = 0;
        unsigned int m_fragment_shader = 0;
        unsigned int m_shader_program = 0;
        unsigned int m_vbo = 0;
        unsigned int m_vao = 0;


    public:
        SceneHelloTriangle();

        static std::string StaticName() { return "01_HelloTriangle"; }

        void OnUpdate(double delta_time) override;
        void OnRender() override;
        void OnImGuiRender() override;
};
