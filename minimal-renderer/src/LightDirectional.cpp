#include <cmath>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/string_cast.hpp>

#include "LightDirectional.h"
#include "Log.h"
#include "Material.h"


constexpr Log::Group k_log_light{"Light"};
constexpr float k_light_scale = 0.1f;

DirectionalLight::DirectionalLight(const Transform& transform, const glm::vec3& ambient, const glm::vec3& diffuse, const glm::vec3& specular)
    : Light(transform, ambient, diffuse, specular)
{
#ifndef NDEBUG
    Log::Add(Log::Level::DEBUG, k_log_light,
        "Directional light {{\n"
        "  Ambient:   {}\n"
        "  Diffuse:   {}\n"
        "  Specular:  {}\n"
        "}}",
        glm::to_string(m_ambient),
        glm::to_string(m_diffuse),
        glm::to_string(m_specular));
#endif
}

void DirectionalLight::Update(const glm::mat4& projection, const glm::mat4& camera_view)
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

glm::vec3 DirectionalLight::GetDirection() {
    constexpr auto k_down = glm::vec3(0.0f, -1.0f, 0.0f);
    return glm::normalize(glm::mat3(GetTransformMatrix()) * k_down);
}

void DirectionalLight::SetDirection(const glm::vec3& direction) {
    const glm::vec3 d = glm::normalize(direction);
    SetRotation({
        glm::degrees(std::atan2(-d.z, -d.y)),
        0.0f,
        glm::degrees(std::asin(glm::clamp(d.x, -1.0f, 1.0f)))
    });
}