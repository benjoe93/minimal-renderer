#pragma once
#include <glad/glad.h>

/**
 * Element buffer (EBO) holding indices into a vertex buffer. Each unique vertex is stored once in the VBO,
 * and the indices define which vertices form each triangle.
 */
class IndexBuffer
{
private:
    GLuint m_renderer_id;
    size_t m_count;

public:
    IndexBuffer(const GLuint *data, size_t count);
    ~IndexBuffer();

    IndexBuffer(const IndexBuffer&) = delete;
    IndexBuffer& operator=(const IndexBuffer&) = delete;
    IndexBuffer(IndexBuffer&& other) noexcept;
    IndexBuffer& operator=(IndexBuffer&& other) noexcept;

    void Bind() const;
    void Unbind() const;

    GLuint GetId() const { return m_renderer_id; }
    size_t GetCount() const { return m_count; }
};