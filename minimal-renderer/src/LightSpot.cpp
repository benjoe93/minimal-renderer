#include <iostream>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/string_cast.hpp>

#include "Material.h"
#include "LightSpot.h"
#include "Log.h"

constexpr Log::Group k_log_light{"Light"};
constexpr float k_light_scale = 0.1f;

SpotLight::SpotLight(const glm::vec3& position, const glm::vec3& direction, float inner_angle, float outer_angle, const glm::vec3& ambient, const glm::vec3& diffuse, const glm::vec3& specular)
    : Light(position, ambient, diffuse, specular),
    m_direction(direction),
    m_inner_angle(inner_angle),
    m_outer_angle(outer_angle)
{
#ifndef NDEBUG
    Log::Add(Log::Level::DEBUG, k_log_light,
        "Spotlight {{\n"
        "  Position:    {}\n"
        "  Direction:   {}\n"
        "  Ambient:     {}\n"
        "  Diffuse:     {}\n"
        "  Specular:    {}\n"
        "  Inner Angle: {}\n"
        "  Outer Angle: {}\n"
        "  Const:       {}\n"
        "  Linear:      {}\n"
        "  Quadratic:   {}\n"
        "}}",
        glm::to_string(m_position),
        glm::to_string(m_direction),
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
    glm::mat4 model = glm::translate(glm::mat4(1.0f), m_position);

    constexpr auto k_up = glm::vec3(0.0f, 1.0f, 0.0f);
    const glm::vec3 target = m_position + m_direction;
    const glm::mat4 look_at_matrix = glm::lookAt(m_position, target, k_up);

    // Extract rotation from lookAt
    const auto rotation_matrix = glm::mat3(look_at_matrix);
    model = model * glm::mat4(rotation_matrix);
    model = glm::scale(model, glm::vec3(k_light_scale));

    const glm::mat4 mvp = projection * camera_view * model;

    m_material->SetUniform("mvp", mvp);
    m_material->SetUniform("u_lightColor", m_diffuse);
}
