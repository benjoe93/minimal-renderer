#pragma once
#include <memory>
#include <glm/glm.hpp>
#include "LightDirectional.h"
#include "LightPoint.h"
#include "LightSpot.h"
#include "../Scene.h"
#include "Material.h"

class Renderer;
class VertexArray;
class VertexBuffer;
class IndexBuffer;

struct LightData
{
    glm::vec3 position;
    glm::vec3 color;
};

class SceneMultipleLights : public Scene
{
private:
    std::unique_ptr<VertexArray>                m_object_vao;
    std::unique_ptr<VertexBuffer>               m_object_vbo;
    std::unique_ptr<IndexBuffer>                m_object_ebo;
    std::vector<std::shared_ptr<Material> > m_object_materials;

    std::unique_ptr<DirectionalLight>           m_directional_light;
    std::vector<std::unique_ptr<PointLight>>    m_point_lights;
    std::unique_ptr<SpotLight>                  m_spot_light;

    glm::vec3 m_background_color{ 0.18f,  0.23f, 0.24f };
    float m_object_color[3] = { 1.0f,  0.5f, 0.31f };

    float m_light_color[3] = { 1.0f,  1.0f, 1.0f };
    glm::vec3 m_dir_light_direction{ 0.0f, -1.0f, 0.0f };
    std::vector<LightData> m_ptl_data;

public:
    SceneMultipleLights();

    static std::string StaticName() { return "12_MultipleLights"; }

    void OnUpdate(double delta_time) override;
    void OnRender() override;
    void OnInspect() override;
};
