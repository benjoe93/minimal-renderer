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
    std::unique_ptr<Framebuffer> framebuffer;
    RenderBuffer* render_buffer;
    RenderTarget* render_target;

    std::vector<std::unique_ptr<Model>> objects;
    std::unique_ptr<Model> quad;

    std::unique_ptr<Material> quad_material;

public:
    SceneRearViewMirror();
    ~SceneRearViewMirror();

    static std::string StaticName() { return "19_RearViewMirror"; }

    void OnUpdate(double delta_time) override;
    void OnRender() override;
    void OnImGuiRender() override;

    void ConstructScene();
};
