#pragma once
#include <memory>
#include <string>
#include <vector>
#include "../Scene.h"
#include "Model.h"

class SceneTemplate : public Scene
{
private:
    std::vector<std::unique_ptr<Model>> m_objects;

public:
    SceneTemplate();

    static std::string StaticName() { return "00_SceneTemplate"; }

    void OnUpdate(double delta_time) override;
    void OnRender() override;
    void OnImGuiRender() override;
};
