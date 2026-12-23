#include "RenderBuffer.h"

constexpr Log::Group k_log_render_buffer{"RenderBuffer"};

RenderBuffer::RenderBuffer(const GLuint width, const GLuint height)
    : m_renderer_id(0), m_width(width), m_height(height) {
    GLCall(glGenRenderbuffers(1, &m_renderer_id));
    GLCall(glBindRenderbuffer(GL_RENDERBUFFER, m_renderer_id));
    // Combined depth and stencil buffer
    GLCall(glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, width, height));
}

RenderBuffer::~RenderBuffer() {
    if (m_renderer_id != 0) {
        GLCall(glDeleteRenderbuffers(1, &m_renderer_id));
    }
}

RenderBuffer::RenderBuffer(RenderBuffer&& other) noexcept
    : m_renderer_id(std::exchange(other.m_renderer_id, 0)),
      m_width(other.m_width), m_height(other.m_height) {}

RenderBuffer& RenderBuffer::operator=(RenderBuffer&& other) noexcept {
    if (this == &other) return *this;

    if (m_renderer_id != 0) {
        GLCall(glDeleteRenderbuffers(1, &m_renderer_id));
    }
    m_renderer_id = std::exchange(other.m_renderer_id, 0);
    m_width = other.m_width;
    m_height = other.m_height;
    return *this;
}

void RenderBuffer::Bind() const {
    GLCall(glBindRenderbuffer(GL_RENDERBUFFER, m_renderer_id));
}

void RenderBuffer::Unbind() const {
    GLCall(glBindRenderbuffer(GL_RENDERBUFFER, 0));
}

void RenderBuffer::Resize(GLuint width, GLuint height) {
    if (width == m_width && height == m_height)
        return;

    m_width = width;
    m_height = height;

    glBindRenderbuffer(GL_RENDERBUFFER, m_renderer_id);
    GLCall(glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, width, height));
}
