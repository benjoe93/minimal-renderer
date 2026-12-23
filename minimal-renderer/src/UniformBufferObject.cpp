#include "UniformBufferObject.h"
#include "Renderer.h"
#include "Log.h"

constexpr Log::Group k_log_uniform_buffer{"UniformBuffer"};

UniformBufferObject::UniformBufferObject(GLsizeiptr size)
    : m_renderer_id(0), m_size(size)
{
    GLCall(glGenBuffers(1, &m_renderer_id));
    Bind();
    // Allocate only; data arrives later. DYNAMIC: rewritten often and read by many draws.
    GLCall(glBufferData(GL_UNIFORM_BUFFER, size, nullptr, GL_DYNAMIC_DRAW));
    Unbind();
}

UniformBufferObject::~UniformBufferObject()
{
    if (m_renderer_id != 0)
    {
        GLCall(glDeleteBuffers(1, &m_renderer_id));
    }
}

UniformBufferObject::UniformBufferObject(UniformBufferObject&& other) noexcept
    : m_renderer_id(other.m_renderer_id),
      m_size(other.m_size)
{
    other.m_renderer_id = 0;
    other.m_size = 0;
}

UniformBufferObject& UniformBufferObject::operator=(UniformBufferObject&& other) noexcept
{
    if (this != &other)
    {
        // Clean up existing resource
        if (m_renderer_id != 0)
        {
            GLCall(glDeleteBuffers(1, &m_renderer_id));
        }

        // Move new resource
        m_renderer_id = other.m_renderer_id;
        m_size = other.m_size;

        other.m_renderer_id = 0;
        other.m_size = 0;
    }
    return *this;
}

void UniformBufferObject::Bind() const
{
    GLCall(glBindBuffer(GL_UNIFORM_BUFFER, m_renderer_id));
}

void UniformBufferObject::Unbind() const
{
    GLCall(glBindBuffer(GL_UNIFORM_BUFFER, 0));
}

void UniformBufferObject::SetRange(GLuint idx, GLintptr offset, GLsizeiptr size) const
{
    GLCall(glBindBufferRange(GL_UNIFORM_BUFFER, idx, m_renderer_id, offset, size));
}

void UniformBufferObject::StoreData(GLintptr offset, GLsizeiptr size, const void* data) const
{
    if (offset + size > m_size)
    {
        Log::Add(Log::Level::WARNING, k_log_uniform_buffer, "StoreData would exceed buffer bounds!");
        return;
    }

    Bind();
    GLCall(glBufferSubData(GL_UNIFORM_BUFFER, offset, size, data));
}
