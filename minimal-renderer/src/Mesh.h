#pragma once
#include <iostream>
#include <vector>

#include <glm/glm.hpp>

#include "VertexArray.h"
#include "VertexBuffer.h"
#include "IndexBuffer.h"
#include "Texture2D.h"

class Material;

/**
 * Per-vertex data layout of a Mesh: attribute 0 position, 1 normal, 2 texture coordinates.
 */
struct Vertex
{
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec2 tex_coords;
};

/**
 * Indexed geometry on the GPU (VAO, VBO, EBO) with the ID of the material slot it uses.
 */
class Mesh
{
private:
    std::unique_ptr<VertexArray>  m_vao;
    std::unique_ptr<VertexBuffer> m_vbo;
    std::unique_ptr<IndexBuffer>  m_ebo;

    uint32_t m_material_slot_id = 0;

public:
    Mesh(std::vector<Vertex> vertices, std::vector<GLuint> indices);
    ~Mesh() = default;

    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;
    Mesh(Mesh&&) = default;
    Mesh& operator=(Mesh&&) = default;

    VertexArray& GetVertexArray() const { return *m_vao; }
    VertexBuffer& GetVertexBuffer() const { return *m_vbo; }
    IndexBuffer& GetIndexBuffer() const { return *m_ebo; }

    uint32_t GetMaterialSlotId() const { return m_material_slot_id; }
    void SetMaterialSlotId(uint32_t slot_id) { m_material_slot_id = slot_id; }
};