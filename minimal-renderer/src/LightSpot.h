#pragma once
#include "Light.h"
#include "Renderer.h"

class VertexBuffer;
class Material;

/**
 * Cone-shaped light with distance falloff. Inner and outer angles are full cone angles in degrees.
 */
class SpotLight : public Light
{
private:
    static constexpr float k_default_constant = 1.0f;
    static constexpr float k_default_linear = 0.09f;
    static constexpr float k_default_quadratic = 0.032f;

    float m_inner_angle;
    float m_outer_angle;

    float m_constant  = k_default_constant;
    float m_linear    = k_default_linear;
    float m_quadratic = k_default_quadratic;

public:
    SpotLight(const Transform& transform, float inner_angle, float outer_angle, const glm::vec3& ambient, const glm::vec3& diffuse, const glm::vec3& specular);

    void Update(const glm::mat4& projection, const glm::mat4& camera_view) override;

    glm::vec3 GetDirection();

    float GetInnerAngle() const { return m_inner_angle; }
    float GetOuterAngle() const { return m_outer_angle; }
    float GetConstant() const { return m_constant; }
    float GetLinear() const { return m_linear; }
    float GetQuadratic() const { return m_quadratic; }

    void SetDirection(const glm::vec3& direction);

    void SetInnerAngle(const float new_angle) { m_inner_angle = new_angle; };
    void SetOuterAngle(const float new_angle) { m_outer_angle = new_angle; };
    void SetConstant(const float value) { m_constant = value; }
    void SetLinear(const float value) { m_linear = value; }
    void SetQuadratic(const float value) { m_quadratic = value; }
};