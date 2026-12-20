#pragma once
#include <vector>
#include "../Scene.h"
#include "Model.h"

class Renderer;
class VertexArray;
class VertexBuffer;
class IndexBuffer;
class Shader;

class SceneGeoShader : public Scene
{
private:
    Model* m_object;
    Shader* m_shader;
    VertexArray* m_va;
    VertexBuffer* m_vb;

public:
    SceneGeoShader();
    ~SceneGeoShader();

    static std::string StaticName() { return "22_GeometryShader"; }

    void OnUpdate(double delta_time) override;
    void OnRender() override;
    void OnImGuiRender() override;

    void Houses_constructor();
    void Houses_update();
    void Houses_render();
};
