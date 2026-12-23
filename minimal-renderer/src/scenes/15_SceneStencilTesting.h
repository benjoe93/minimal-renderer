#pragma once
#include <memory>
#include "../Scene.h"
#include "Model.h"

class Renderer;
class VertexArray;
class VertexBuffer;
class IndexBuffer;

class SceneStencilTesting : public Scene
{
private:
    std::vector<std::unique_ptr<Model>> m_objects;
    std::vector<std::unique_ptr<Model>> m_outline_objects;

public:
    SceneStencilTesting();

    static std::string StaticName() { return "15_StencilTest"; }

    void OnUpdate(double delta_time) override;
    void OnRender() override;
    void OnImGuiRender() override;
};
