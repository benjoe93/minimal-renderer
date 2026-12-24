#pragma once
#include <filesystem>
#include <string>
#include <vector>

#include "Renderer.h"
#include "UniformBufferObject.h"

enum class ShaderType {
    VERTEX = GL_VERTEX_SHADER,
    FRAGMENT = GL_FRAGMENT_SHADER,
    GEOMETRY = GL_GEOMETRY_SHADER,
    COMPUTE = GL_COMPUTE_SHADER,
};

/**
 * GL program built from vertex, fragment and optional geometry files.
 * Caches uniform locations and can rebuild when the files change.
 */
class Shader {
private:
    GLuint m_renderer_id = 0;

    std::string m_vertex_path;
    std::string m_fragment_path;
    std::string m_geometry_path;

    std::filesystem::file_time_type m_vertex_time;
    std::filesystem::file_time_type m_fragment_time;
    std::filesystem::file_time_type m_geometry_time;

    std::vector<std::pair<std::string, UniformBufferObject*>> u_uniform_buffers;
    mutable std::unordered_map<std::string, GLint> m_uniform_cache;

public:
    Shader(std::string vertex_path, std::string fragment_path, std::string geometry_path = {});

    ~Shader();

    bool Reload();

    bool NeedsReload();

    Shader(const Shader&) = delete;

    Shader& operator=(const Shader&) = delete;

    Shader(Shader&& other) noexcept;

    Shader& operator=(Shader&& other) noexcept;

    void Bind() const;

    void Unbind() const;

    // utility uniform functions
    bool GetUniformLocation(const std::string& name, int& location) const;

    void SetUniform(const std::string& name, bool value);

    void SetUniform(const std::string& name, int value);

    void SetUniform(const std::string& name, float value);

    void SetUniform(const std::string& name, float x, float y, float z);

    void SetUniform(const std::string& name, float x, float y, float z, float w);

    void SetUniform(const std::string& name, const glm::mat4& value);

    void PrintShaderFiles() const;

    GLuint GetId() const { return m_renderer_id; }
    const std::string& GetVertexPath() const { return m_vertex_path; }
    const std::string& GetFragmentPath() const { return m_fragment_path; }

    void BindUniformBuffer(const std::string& block_name, UniformBufferObject* buffer);

    GLuint GetUniformBlockIndex(const std::string& block_name) const;

private:
    GLuint BuildShader();

    static std::string LoadShaderCode(const std::string& file_path);

    static bool CompileShader(const char* shader_code, ShaderType shader_type, GLuint& shader_id);

    void ApplyUniformBlockBindings();

    void UpdateFileTimes();
};
