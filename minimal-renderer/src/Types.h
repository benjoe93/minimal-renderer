#pragma once
#include "glm/vec3.hpp"

/**
 * Location, rotation (Euler angles in degrees) and scale.
 */
struct Transform
{
    glm::vec3 location = glm::vec3(0.0f);
    glm::vec3 rotation = glm::vec3(0.0f);
    glm::vec3 scale    = glm::vec3(1.0f);
};
