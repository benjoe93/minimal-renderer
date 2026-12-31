#include "Renderer.h"
#include "00_SceneClearColor.h"

#include "SceneRegistry.h"
#include "ui/Inspector.h"

SceneClearColor::SceneClearColor()
    : Scene(StaticName())
{}

void SceneClearColor::OnRender()
{
    Renderer::Get().SetBackgroundColor({ m_clear_color[0], m_clear_color[1], m_clear_color[2], m_clear_color[3] });
}

void SceneClearColor::OnInspect() {
    Inspector::AddColor("Clear Color", m_clear_color);
}

REGISTER_SCENE(SceneClearColor);
