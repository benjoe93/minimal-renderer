#pragma once
#include <memory>
#include "../Scene.h"
#include "Model.h"
#include "Framebuffer.h"
#include "RenderBuffer.h"

class Renderer;
class RenderTarget;

class SceneRearViewMirror : public Scene
{
private:
    std::unique_ptr<Framebuffer> m_framebuffer;

    std::vector<std::unique_ptr<Model>> m_objects;
    std::unique_ptr<Model> m_quad;

    std::shared_ptr<Material> m_quad_material;

public:
    SceneRearViewMirror();

    static std::string StaticName() { return "19_RearViewMirror"; }

    void OnUpdate(double delta_time) override;
    void OnRender() override;
    void OnImGuiRender() override;

    void ConstructScene();
};
