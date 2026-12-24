#pragma once
#include "Renderer.h"

/**
 * Depth24/stencil8 renderbuffer for framebuffer attachments that are never sampled in a shader.
 */
class RenderBuffer
{
private:
    GLuint m_renderer_id;
    GLuint m_width;
    GLuint m_height;

public:
    RenderBuffer(GLuint width, GLuint height);
    ~RenderBuffer();

    RenderBuffer(const RenderBuffer&) = delete;
    RenderBuffer& operator=(const RenderBuffer&) = delete;
    RenderBuffer(RenderBuffer&& other) noexcept;
    RenderBuffer& operator=(RenderBuffer&& other) noexcept;

    void Bind() const;
    void Unbind() const;

    void Resize(GLuint width, GLuint height);

    GLuint GetId() const { return m_renderer_id; }
    GLuint GetWidth() const { return m_width; }
    GLuint GetHeight() const { return m_height; }
};