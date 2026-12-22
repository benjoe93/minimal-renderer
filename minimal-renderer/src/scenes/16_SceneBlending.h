#pragma once
#include <memory>
#include "../Scene.h"
#include "Model.h"

class Renderer;
class VertexArray;
class VertexBuffer;
class IndexBuffer;

class SceneBlending : public Scene
{
private:
    std::vector<std::unique_ptr<Model>> m_objects;
    std::vector<std::unique_ptr<Model>> m_transparent_objects;
    std::vector<glm::vec3> m_window_loc;
    std::vector<glm::vec3> m_vegetation_loc;

public:
    SceneBlending();

    static std::string StaticName() { return "16_Blending"; }

    void OnUpdate(double delta_time) override;
    void OnRender() override;
    void OnImGuiRender() override;
};
