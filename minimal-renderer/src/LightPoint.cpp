#include <iostream>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/string_cast.hpp>

#include "LightPoint.h"
#include "Log.h"

constexpr Log::Group k_log_light{"Light"};
PointLight::PointLight(const glm::vec3& position, const glm::vec3& ambient, const glm::vec3& diffuse, const glm::vec3& specular)
    : Light(position, ambient, diffuse, specular)
{
#ifndef NDEBUG
    Log::Add(Log::Level::DEBUG, k_log_light,
        "Point light {{\n"
        "  Position:  {}\n"
        "  Ambient:   {}\n"
        "  Diffuse:   {}\n"
        "  Specular:  {}\n"
        "  Const:     {}\n"
        "  Linear:    {}\n"
        "  Quadratic: {}\n"
        "}}",
        glm::to_string(m_position),
        glm::to_string(m_ambient),
        glm::to_string(m_diffuse),
        glm::to_string(m_specular),
        m_constant,
        m_linear,
        m_quadratic);
#endif
}
