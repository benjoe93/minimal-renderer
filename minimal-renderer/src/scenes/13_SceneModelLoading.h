#pragma once
#include <memory>
#include "LightDirectional.h"
#include "LightPoint.h"
#include "LightSpot.h"
#include "../Scene.h"
#include "Model.h"

class Renderer;
class VertexArray;
class VertexBuffer;
class IndexBuffer;

struct PointLightData
{
    float position[3];
    float color[3];
};

class SceneModelLoading : public Scene
{
private:
    std::unique_ptr<DirectionalLight>           m_directional_light;
    std::vector<std::unique_ptr<PointLight>>    m_point_lights;
    std::unique_ptr<SpotLight>                  m_spot_light;

    std::unique_ptr<Model> m_object;

public:
    SceneModelLoading();

    static std::string StaticName() { return "13_ModelLoading"; }

    void OnUpdate(double delta_time) override;
    void OnRender() override;
    void OnImGuiRender() override;
};
