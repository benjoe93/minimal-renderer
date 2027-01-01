#pragma once
#include <memory>
#include "Framebuffer.h"

class RenderBuffer;
class RenderTarget;

/**
 * Off-screen framebuffer the scene renders into, shown in an ImGui window and resized to fit it.
 */
class Viewport {
private:
    std::unique_ptr<Framebuffer> m_framebuffer;

    int m_id = 0;
    int m_width = 0;
    int m_height = 0;
    int m_new_width = 0;
    int m_new_height = 0;
    std::string m_viewport_name;


public:
    Viewport(int id = 0);
    ~Viewport();

    // Bind framebuffer for scene rendering
    void Bind();
    // Unbind back to screen
    void Unbind();
    // Resize the framebuffer attachments
    void Resize(int width, int height);
    // Display the viewport in an ImGui window
    void RenderImGuiWindow();

    int GetWidth() const { return m_width; }
    int GetHeight() const { return m_height; }
    int GetId() const { return m_id; }
    const std::string& GetViewportName() const { return m_viewport_name; }
};