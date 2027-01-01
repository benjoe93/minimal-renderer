#pragma once
#include <glm/glm.hpp>
#include "Types.h"

class Entity {
protected:
    Transform m_transform{};

private:
    glm::mat4 m_transform_matrix = glm::mat4(1.0);
    bool m_matrix_dirty = true;

public:
    explicit Entity(const Transform& transform = {});
    virtual ~Entity() = default;

    const Transform& GetTransform() const { return m_transform; }
    const glm::vec3& GetLocation() const { return m_transform.location; }
    const glm::vec3& GetRotation() const { return m_transform.rotation; }
    const glm::vec3& GetScale() const { return m_transform.scale; }

    void SetTransform(const Transform& new_transform);
    void SetLocation(const glm::vec3& new_location);
    void SetRotation(const glm::vec3& new_rotation);
    void SetScale(float new_scale);
    void SetScale(const glm::vec3& new_scale);

    void SetLocationOffset(const glm::vec3& new_location);
    void SetRotationOffset(const glm::vec3& new_rotation);

    glm::mat4 GetTransformMatrix();

    virtual void Inspect();

private:
    void UpdateTransformMatrix();

};
