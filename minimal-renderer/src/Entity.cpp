#include "Entity.h"
#include "ui/Inspector.h"

Entity::Entity(const Transform& transform) : m_transform(transform) {
}

void Entity::SetTransform(const Transform& new_transform) {
    m_transform = new_transform;
    m_matrix_dirty = true;
}

void Entity::SetLocation(const glm::vec3& new_location) {
    m_transform.location = new_location;
    m_matrix_dirty = true;
}

void Entity::SetRotation(const glm::vec3& new_rotation) {
    m_transform.rotation = new_rotation;
    m_matrix_dirty = true;
}

void Entity::SetScale(const float new_scale) {
    m_transform.scale = glm::vec3{new_scale};
    m_matrix_dirty = true;
}

void Entity::SetScale(const glm::vec3& new_scale) {
    m_transform.scale = new_scale;
    m_matrix_dirty = true;
}

void Entity::SetLocationOffset(const glm::vec3& new_location) {
    m_transform.location += new_location;
    m_matrix_dirty = true;
}

void Entity::SetRotationOffset(const glm::vec3& new_rotation) {
    m_transform.rotation += new_rotation;
    m_matrix_dirty = true;
}

glm::mat4 Entity::GetTransformMatrix() {
    UpdateTransformMatrix();
    return m_transform_matrix;
}

void Entity::Inspect() {
    Transform transform = m_transform;
    bool changed = false;

    Inspector::Group("Transform", [&] {
        changed |= Inspector::AddDrag("Location", transform.location, 0.0f, 0.0f);
        changed |= Inspector::AddDrag("Rotation", transform.rotation, 0.0f, 0.0f);
        changed |= Inspector::AddDrag("Scale", transform.scale, 0.0f, 0.0f);
    });

    if (changed) {
        SetTransform(transform);
    }
}

void Entity::UpdateTransformMatrix() {
    if (!m_matrix_dirty) return;

    m_transform_matrix = glm::mat4{1.0f};
    m_transform_matrix = glm::translate(m_transform_matrix, m_transform.location);

    constexpr glm::vec3 k_x_axis{1.0f, 0.0f, 0.0f};
    constexpr glm::vec3 k_y_axis{0.0f, 1.0f, 0.0f};
    constexpr glm::vec3 k_z_axis{0.0f, 0.0f, 1.0f};

    m_transform_matrix = glm::rotate(m_transform_matrix, glm::radians(m_transform.rotation.x), k_x_axis);
    m_transform_matrix = glm::rotate(m_transform_matrix, glm::radians(m_transform.rotation.y), k_y_axis);
    m_transform_matrix = glm::rotate(m_transform_matrix, glm::radians(m_transform.rotation.z), k_z_axis);

    m_transform_matrix = glm::scale(m_transform_matrix, m_transform.scale);
    m_matrix_dirty = false;
}
