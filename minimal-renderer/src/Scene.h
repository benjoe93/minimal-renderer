#pragma once
#include <string>
#include "Log.h"

class Renderer;

/**
 * Base class for a demo scene. Override OnUpdate, OnRender and OnImGuiRender.
 */
class Scene
{
protected:
    static constexpr Log::Group k_log_group{"Scene"}; // shared by all scenes

    std::string m_name;

public:
    Scene(const std::string &scene_name) : m_name(scene_name) {}
    virtual ~Scene(){}

    virtual void OnUpdate(double delta_time) {}
    virtual void OnRender() {}
    virtual void OnImGuiRender() {}

    std::string GetSceneName() const { return m_name; }
};
