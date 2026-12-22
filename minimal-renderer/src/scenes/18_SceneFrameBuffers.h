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
    std::unique_ptr<Framebuffer> framebuffer;
    RenderBuffer* render_buffer;
    RenderTarget* render_target;

    std::vector<std::unique_ptr<Model>> objects;
    std::unique_ptr<Model> quad_normal;
    std::unique_ptr<Model> quad_negative;
    std::unique_ptr<Model> quad_grayscale;
    std::unique_ptr<Model> quad_blur;
    std::unique_ptr<Model> quad_sharpen;
    std::unique_ptr<Model> quad_edge;

    std::shared_ptr<Material> quad_material;

public:
    SceneFramebuffer();
    ~SceneFramebuffer();

    static std::string StaticName() { return "18_Framebuffers"; }

    void OnUpdate(double delta_time) override;
    void OnRender() override;
    void OnImGuiRender() override;

    void ConstructScene();
};
