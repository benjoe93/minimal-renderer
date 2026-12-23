#pragma once
#include <memory>
#include "../Scene.h"
#include "Model.h"
#include "Framebuffer.h"
#include "RenderBuffer.h"

class Renderer;
class RenderTarget;

class SceneFramebuffer: public Scene
{
private:
    std::unique_ptr<Framebuffer> m_framebuffer;

    std::vector<std::unique_ptr<Model>> m_objects;
    std::unique_ptr<Model> m_quad_normal;
    std::unique_ptr<Model> m_quad_negative;
    std::unique_ptr<Model> m_quad_grayscale;
    std::unique_ptr<Model> m_quad_blur;
    std::unique_ptr<Model> m_quad_sharpen;
    std::unique_ptr<Model> m_quad_edge;

    std::shared_ptr<Material> m_quad_material;

public:
    SceneFramebuffer();

    static std::string StaticName() { return "18_Framebuffers"; }

    void OnUpdate(double delta_time) override;
    void OnRender() override;
    void OnImGuiRender() override;

    void ConstructScene();
};
