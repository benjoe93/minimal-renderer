#include "RenderTarget.h"
#include "RenderBuffer.h"
#include "Framebuffer.h"
#include "Log.h"

constexpr Log::Group k_log_framebuffer{"Framebuffer"};

Framebuffer::Framebuffer() {
    GLCall(glGenFramebuffers(1, &m_renderer_id));
    GLCall(glBindFramebuffer(GL_FRAMEBUFFER, m_renderer_id));
}

Framebuffer::~Framebuffer() {
    if (m_renderer_id != 0) {
        GLCall(glDeleteFramebuffers(1, &m_renderer_id));
    }
}

Framebuffer::Framebuffer(Framebuffer&& other) noexcept
    : m_renderer_id(std::exchange(other.m_renderer_id, 0)),
      m_width(other.m_width), m_height(other.m_height),
      m_render_buffers(std::move(other.m_render_buffers)),
      m_render_targets(std::move(other.m_render_targets)) {
}

Framebuffer& Framebuffer::operator=(Framebuffer&& other) noexcept {
    if (this == &other) return *this;

    if (m_renderer_id != 0) {
        GLCall(glDeleteFramebuffers(1, &m_renderer_id));
    }
    m_renderer_id = std::exchange(other.m_renderer_id, 0);
    m_width = other.m_width;
    m_height = other.m_height;
    m_render_buffers = std::move(other.m_render_buffers);
    m_render_targets = std::move(other.m_render_targets);
    return *this;
}

void Framebuffer::Bind() const {
    GLCall(glBindFramebuffer(GL_FRAMEBUFFER, m_renderer_id));
}

void Framebuffer::Unbind() const {
    GLCall(glBindFramebuffer(GL_FRAMEBUFFER, 0));
}

void Framebuffer::Resize(GLuint width, GLuint height) {
    if (width == m_width && height == m_height)
        return;

    m_width = width;
    m_height = height;

    if (!m_render_buffers.empty()) {
        for (auto it = m_render_buffers.begin(); it != m_render_buffers.end(); ++it) {
            it->second->Resize(m_width, m_height);
        }
    }
    if (!m_render_targets.empty()) {
        for (auto it = m_render_targets.begin(); it != m_render_targets.end(); ++it) {
            it->second->Resize(m_width, m_height);
        }
    }
}

void Framebuffer::AttachRenderTarget(AttachmentTarget target, GLuint width, GLuint height, GLuint nr_channels) {
    m_render_targets[target] = std::make_unique<RenderTarget>(width, height, nr_channels);

    GLCall(
        glFramebufferTexture2D(
            GL_FRAMEBUFFER,
            static_cast<GLenum>(target),
            GL_TEXTURE_2D,
            m_render_targets[target].get()->GetId(),
            0
        )
    );

    Validate();
}

void Framebuffer::AttachRenderBuffer(AttachmentTarget target, GLuint width, GLuint height) {
    m_render_buffers[target] = std::make_unique<RenderBuffer>(width, height);

    GLCall(
        glFramebufferRenderbuffer(
            GL_FRAMEBUFFER,
            static_cast<GLenum>(target),
            GL_RENDERBUFFER,
            m_render_buffers[target].get()->GetId()
        )
    );

    Validate();
}

RenderTarget* Framebuffer::GetRenderTarget(const AttachmentTarget target) const {
    if (auto it = m_render_targets.find(target); it != m_render_targets.end())
        return it->second.get();
    return nullptr;
}

bool Framebuffer::IsComplete() const {
    GLint previous = 0;
    glGetIntegerv(GL_FRAMEBUFFER_BINDING, &previous);

    glBindFramebuffer(GL_FRAMEBUFFER, m_renderer_id);

    GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
    if (status != GL_FRAMEBUFFER_COMPLETE) {
        Log::Add(Log::Level::ERROR, k_log_framebuffer, "FBO error: {}", status);
    }

    glBindFramebuffer(GL_FRAMEBUFFER, previous);

    return status == GL_FRAMEBUFFER_COMPLETE;
}

void Framebuffer::Validate() const {
    switch (const auto error = glCheckFramebufferStatus(GL_FRAMEBUFFER)) {
        case GL_FRAMEBUFFER_COMPLETE:
            return;
        case GL_FRAMEBUFFER_INCOMPLETE_ATTACHMENT:
            Log::Add(Log::Level::ERROR, k_log_framebuffer,
                     "{} error: Not all framebuffer attachment points are framebuffer attachment complete. {}",
                     m_renderer_id, error);
            break;
        case GL_FRAMEBUFFER_INCOMPLETE_MISSING_ATTACHMENT:
            Log::Add(Log::Level::ERROR, k_log_framebuffer, "{} error: No images are attached to the framebuffer. {}",
                     m_renderer_id,
                     error);
            break;
        case GL_FRAMEBUFFER_INCOMPLETE_DRAW_BUFFER:
            Log::Add(Log::Level::ERROR, k_log_framebuffer,
                     "{} error: value of GL_FRAMEBUFFER_ATTACHMENT_OBJECT_TYPE is GL_NONE for any color attachment point(s) named by GL_DRAW_BUFFERi. {}",
                     m_renderer_id, error);
            break;
        case GL_FRAMEBUFFER_INCOMPLETE_READ_BUFFER:
            Log::Add(Log::Level::ERROR, k_log_framebuffer,
                     "{} error: GL_READ_BUFFER is not GL_NONE and the value of GL_FRAMEBUFFER_ATTACHMENT_OBJECT_TYPE is GL_NONE for the color attachment point named by GL_READ_BUFFER. {}",
                     m_renderer_id, error);
            break;
        case GL_FRAMEBUFFER_UNSUPPORTED:
            Log::Add(Log::Level::ERROR, k_log_framebuffer,
                     "{} error: The combination of internal formats of the attached images violates an implementation-dependent set of restrictions. {}",
                     m_renderer_id, error);
            break;
        case GL_FRAMEBUFFER_INCOMPLETE_MULTISAMPLE:
            Log::Add(Log::Level::ERROR, k_log_framebuffer,
                     "{} error: the value of GL_RENDERBUFFER_SAMPLES is not the same for all attached renderbuffers, or the value of GL_TEXTURE_FIXED_SAMPLE_LOCATIONS is not the same for all attached textures. {}",
                     m_renderer_id, error);
            break;
        case GL_FRAMEBUFFER_INCOMPLETE_LAYER_TARGETS:
            Log::Add(Log::Level::ERROR, k_log_framebuffer,
                     "{} error: any framebuffer attachment is layered, and any populated attachment is not layered, or if all populated color attachments are not from textures of the same target. {}",
                     m_renderer_id, error);
            break;
        default:
            Log::Add(Log::Level::ERROR, k_log_framebuffer, "{} error: Unknown framebuffer error. {}", m_renderer_id,
                     error);
            break;
    }
}
