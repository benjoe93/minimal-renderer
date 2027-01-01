#include <iostream>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/string_cast.hpp>

#include "Material.h"
#include "LightSpot.h"
#include "Log.h"
#include "ui/Inspector.h"

constexpr Log::Group k_log_light{"Light"};
constexpr float k_light_scale = 0.1f;

SpotLight::SpotLight(const Transform& transform, float inner_angle, float outer_angle, const glm::vec3& ambient, const glm::vec3& diffuse, const glm::vec3& specular)
    : Light(transform, ambient, diffuse, specular),
    m_inner_angle(inner_angle),
    m_outer_angle(outer_angle)
{
#ifndef NDEBUG
    Log::Add(Log::Level::DEBUG, k_log_light,
        "Spotlight {{\n"
        "  Ambient:     {}\n"
        "  Diffuse:     {}\n"
        "  Specular:    {}\n"
        "  Inner Angle: {}\n"
        "  Outer Angle: {}\n"
        "  Const:       {}\n"
        "  Linear:      {}\n"
        "  Quadratic:   {}\n"
        "}}",
        glm::to_string(m_ambient),
        glm::to_string(m_diffuse),
        glm::to_string(m_specular),
        m_inner_angle,
        m_outer_angle,
        m_constant,
        m_linear,
        m_quadratic);
#endif
}

void SpotLight::Update(const glm::mat4& projection, const glm::mat4& camera_view)
{
    glm::mat4 model = GetTransformMatrix();
    model = glm::rotate(model, glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f)); // quad normal z->y
    model = glm::scale(model, glm::vec3(k_light_scale));

    const glm::mat4 mvp = projection * camera_view * model;


    for (const auto& mat: m_editor_model->GetAllMaterials()) {
        mat->SetUniform("mvp", mvp);
        mat->SetUniform("u_lightColor", m_diffuse);
    }
}

glm::vec3 SpotLight::GetDirection() {
    constexpr auto k_down = glm::vec3(0.0f, -1.0f, 0.0f);
    return glm::normalize(glm::mat3(GetTransformMatrix()) * k_down);
}

void SpotLight::SetDirection(const glm::vec3& direction) {
    const glm::vec3 d = glm::normalize(direction);
    SetRotation({
        glm::degrees(std::atan2(-d.z, -d.y)),
        0.0f,
        glm::degrees(std::asin(glm::clamp(d.x, -1.0f, 1.0f)))
    });
}