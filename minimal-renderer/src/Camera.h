#pragma once
#include "Renderer.h"

/**
 * Fly camera: position, orientation (yaw/pitch/roll) and perspective settings.
 * Provides the view and projection matrices.
 */
class Camera
{
private:
    static constexpr float k_default_speed = 2.5f;
    static constexpr float k_default_fov = 45.0f;
    static constexpr float k_default_plane_near = 0.1f;
    static constexpr float k_default_plane_far = 100.0f;

    unsigned int m_renderer_id;

    float m_cam_speed = k_default_speed;

    float m_fov = k_default_fov;
    float m_plane_near = k_default_plane_near;
    float m_plane_far  = k_default_plane_far;
    float m_aspect_ratio = 1.0f;

    float m_pitch = 0.0f, m_yaw = -90.0f, m_roll = 0.0f;
    glm::vec3 m_cam_position{}, m_cam_direction{}, m_cam_up{};
    glm::vec3 m_world_up{}; // up vector before roll

public:
    Camera(const unsigned int id, const glm::vec3& position, const glm::vec3& front = glm::vec3(0.0f, 0.0f, -1.0f), const glm::vec3& up = glm::vec3(0.0f, 1.0f, 0.0f));
    ~Camera() = default;

    glm::mat4 GetViewMatrix() const;

    void SetPosition(const glm::vec3& new_pos) { m_cam_position = new_pos; }
    void SetPitch(const float new_pitch);
    void SetYaw(const float new_yaw);
    void SetRoll(const float new_roll);
    void AddPitch(const float new_pitch);
    void AddYaw(const float new_yaw);
    void AddRoll(const float new_roll);
    void SetSpeed(const float new_speed) { m_cam_speed = new_speed; }
    void SetFov(const float new_fov) { m_fov = new_fov; }
    void SetNearPlane(const float new_near_plane) { m_plane_near = new_near_plane; }
    void SetFarPlane(const float new_far_plane) { m_plane_far = new_far_plane; }
    void SetAspectRatio(const float new_aspect_ratio) {m_aspect_ratio = new_aspect_ratio; }

    unsigned int GetId() const { return m_renderer_id; }
    glm::vec3 GetPosition() const { return m_cam_position; }
    glm::vec3 GetDirection() const { return m_cam_direction; }
    glm::vec3 GetUpVector() const { return m_cam_up; }
    float GetSpeed() const { return m_cam_speed; }

    float GetPitch() const { return m_pitch; }
    float GetYaw() const { return m_yaw; }
    float GetRoll() const { return m_roll; }

    float GetFov() const { return m_fov; }
    float GetNearPlane() const { return m_plane_near; }
    float GetFarPlane() const { return m_plane_far; }
    float GetAspectRatio() const { return m_aspect_ratio; }

    glm::mat4 GetProjectionMatrix() const;

    void MoveFwd(const double delta_time);
    void MoveBwd(const double delta_time);
    void MoveRight(const double delta_time);
    void MoveLeft(const double delta_time);
    void MoveDown(const double delta_time);
    void MoveUp(const double delta_time);
    void UpdateRotation();

    void Reset();
};