#pragma once
#include <unordered_map>

#include <glad/glad.h>
#include <glm/glm.hpp>

#include "Viewport.h"

class Camera;

enum class CursorState {
    ENABLED = 0,
    DISABLED,
};

/**
 * Singleton for state shared across the app: window size, cursor state, cameras and viewport.
 * Owns none of the objects it points to.
 */
class AppState {
private:
    GLuint m_scr_width = 1280;
    GLuint m_scr_height = 720;

    bool m_cursor_enabled = true;

    glm::vec2 m_cursor_last_pos = {640.0f, 360.0f};

    GLuint m_active_camera = 0;
    std::unordered_map<GLuint, Camera*> m_cameras;
    Viewport* m_viewport;

private:
    AppState() = default;
    ~AppState() = default;
    AppState(const AppState &) = delete;
    AppState& operator = (const AppState &) = delete;

public:
    static AppState& Get();
    int GetScreenWidth() const { return m_scr_width; }
    int GetScreenHeight() const { return m_scr_height; }

    void RegisterCamera(Camera& cam);
    void SetActiveCamera(int cam_id);
    Camera& GetActiveCamera();

    void SetCursorState(CursorState new_state);
    bool GetCursorEnabled() const { return m_cursor_enabled; }

    void SetCursorLastPosition(int x, int y);
    const glm::vec2& GetCursorLastPosition() const { return m_cursor_last_pos; };

    void SetScreenSize(GLuint width, GLuint height);

    void SetViewport(Viewport* viewport) { m_viewport = viewport; }
    Viewport* GetViewport() { return m_viewport; }
};
