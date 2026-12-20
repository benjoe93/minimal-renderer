#include <iostream>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/string_cast.hpp>

#include "LightDirectional.h"
#include "Log.h"


constexpr Log::Group k_log_light{"Light"};
DirectionalLight::DirectionalLight(const glm::vec3& position, const glm::vec3& direction, const glm::vec3& ambient, const glm::vec3& diffuse, const glm::vec3& specular)
    : Light(position, ambient, diffuse, specular), m_direction(direction)
{
#ifndef NDEBUG
    Log::Add(Log::Level::DEBUG, k_log_light,
        "Directional light {{\n"
        "  Direction: {}\n"
        "  Ambient:   {}\n"
        "  Diffuse:   {}\n"
        "  Specular:  {}\n"
        "}}",
        glm::to_string(m_direction),
        glm::to_string(m_ambient),
        glm::to_string(m_diffuse),
        glm::to_string(m_specular));
#endif
}
