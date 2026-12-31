#pragma once

#include "../Scene.h"
#include "glm/glm.hpp"

class Renderer;

class SceneClearColor : public Scene
{
private:
    glm::vec4 m_clear_color{ 0.2f, 0.3f, 0.8f, 1.0f };

public:
    SceneClearColor();

    static std::string StaticName() { return "00_ClearColor"; }
    
    void OnRender() override;
    void OnInspect() override;
};
