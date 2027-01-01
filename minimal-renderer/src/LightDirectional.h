#pragma once
#include "Renderer.h"
#include "Light.h"

class VertexBuffer;
class Material;

/**
 * Light with parallel rays along one direction, like the sun. Position only places the marker quad.
 */
class DirectionalLight : public Light
{
public:
    DirectionalLight(const Transform& transform, const glm::vec3& ambient, const glm::vec3& diffuse, const glm::vec3& specular);

    void Update(const glm::mat4& projection, const glm::mat4& camera_view) override;

    // Direction is (0, -1, 0) rotated by the transform's rotation
    glm::vec3 GetDirection();
    void SetDirection(const glm::vec3& direction);
};
