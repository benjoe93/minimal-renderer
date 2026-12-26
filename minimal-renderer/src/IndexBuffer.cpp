#include "Renderer.h"
#include "IndexBuffer.h"

constexpr Log::Group k_log_index_buffer{"IndexBuffer"};


IndexBuffer::IndexBuffer(const GLuint *data, const size_t count)
    : m_count(count) {
    glGenBuffers(1, &m_renderer_id);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_renderer_id);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, static_cast<GLsizeiptr>(count * sizeof(GLuint)), data, GL_STATIC_DRAW);
}

IndexBuffer::~IndexBuffer() {
    if (m_renderer_id != 0) {
        glDeleteBuffers(1, &m_renderer_id);
    }
}

IndexBuffer::IndexBuffer(IndexBuffer&& other) noexcept
    : m_renderer_id(std::exchange(other.m_renderer_id, 0)),
      m_count(other.m_count) {}

IndexBuffer& IndexBuffer::operator=(IndexBuffer&& other) noexcept {
    if (this == &other) return *this;

    if (m_renderer_id != 0) {
        glDeleteBuffers(1, &m_renderer_id);
    }
    m_renderer_id = std::exchange(other.m_renderer_id, 0);
    m_count = other.m_count;
    return *this;
}

void IndexBuffer::Bind() const {
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_renderer_id);
}

void IndexBuffer::Unbind() const {
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}
