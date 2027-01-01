#pragma once
#include "Renderer.h"
#include "Light.h"

class VertexBuffer;
class Material;

/**
 * Light emitting in all directions from a position, fading with distance (constant, linear, quadratic terms).
 */
class PointLight : public Light
{
private:
    static constexpr float k_default_constant = 1.0f;
    static constexpr float k_default_linear = 0.09f;
    static constexpr float k_default_quadratic = 0.032f;

    float m_constant = k_default_constant;
    float m_linear = k_default_linear;
    float m_quadratic = k_default_quadratic;

public:
    PointLight(const Transform& transform, const glm::vec3& ambient, const glm::vec3& diffuse, const glm::vec3& specular);

    float GetConstant() const { return m_constant; };
    float GetLinear() const { return m_linear; };
    float GetQuadratic() const { return m_quadratic; };

    void SetConstant(const float value) { m_constant = value; }
    void SetLinear(const float value) { m_linear = value; }
    void SetQuadratic(const float value) { m_quadratic = value; }
};