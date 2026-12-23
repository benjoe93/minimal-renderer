#include <glad/glad.h>

#include "Mesh.h"

constexpr Log::Group k_log_mesh{"Mesh"};

Mesh::Mesh(std::vector<Vertex> vertices, std::vector<GLuint> indices)
{
    m_vao = std::make_unique<VertexArray>();
    m_vao->Bind();

    m_vbo = std::make_unique<VertexBuffer>(vertices.data(), vertices.size() * sizeof(Vertex));
    m_vbo->Bind();

    m_ebo = std::make_unique<IndexBuffer>(indices.data(), indices.size());
    m_ebo->Bind();

    m_vao->SetLayout(*m_vbo, 0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), nullptr);
    m_vao->SetLayout(*m_vbo, 1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void*>(offsetof(Vertex, normal)));
    m_vao->SetLayout(*m_vbo, 2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void*>(offsetof(Vertex, tex_coords)));

    m_vao->Unbind();
    m_vbo->Unbind();
    m_ebo->Unbind();
}

