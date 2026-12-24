#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <utility>

#include "Shader.h"
#include "UniformBlocks.h"

#include "Log.h"

constexpr Log::Group k_log_shader{"Shader"};

namespace {
    const char *StageName(ShaderType shader_type) {
        switch (shader_type) {
            case ShaderType::VERTEX: return "VERTEX";
            case ShaderType::FRAGMENT: return "FRAGMENT";
            case ShaderType::GEOMETRY: return "GEOMETRY";
            case ShaderType::COMPUTE: return "COMPUTE";
            default: return "UNKNOWN";
        }
    }
}

Shader::Shader(std::string vertex_path, std::string fragment_path, std::string geometry_path)
    : m_vertex_path(std::move(vertex_path)), m_fragment_path(std::move(fragment_path)),
      m_geometry_path(std::move(geometry_path)) {
    m_renderer_id = BuildShader();
}

Shader::~Shader() {
    if (m_renderer_id != 0) {
        GLCall(glDeleteProgram(m_renderer_id));
    }
}

bool Shader::Reload() {
    const GLuint shader_id = BuildShader();
    if (shader_id == 0) {
        Log::Add(Log::Level::ERROR, k_log_shader, "SHADER::RELOAD_FAILED");
        return false;
    }
    GLCall(glDeleteProgram(m_renderer_id));
    m_renderer_id = shader_id;

    m_uniform_cache.clear();
    ApplyUniformBlockBindings();
    return true;
}

bool Shader::NeedsReload() {
    // A failed lookup (file briefly missing during a save) counts as "no change"
    std::error_code ec;
    auto time = std::filesystem::last_write_time(m_vertex_path, ec);
    if (!ec && time > m_vertex_time) return true;

    time = std::filesystem::last_write_time(m_fragment_path, ec);
    if (!ec && time > m_fragment_time) return true;

    if (!m_geometry_path.empty()) {
        time = std::filesystem::last_write_time(m_geometry_path, ec);
        if (!ec && time > m_geometry_time) return true;
    }
    return false;
}

Shader::Shader(Shader&& other) noexcept
    : m_renderer_id (std::exchange(other.m_renderer_id, 0)),
    m_vertex_path(std::move(other.m_vertex_path)),
    m_fragment_path(std::move(other.m_fragment_path)),
    m_geometry_path(std::move(other.m_geometry_path)),
    m_vertex_time(other.m_vertex_time),
    m_fragment_time(other.m_fragment_time),
    m_geometry_time(other.m_geometry_time),
    u_uniform_buffers(std::move(other.u_uniform_buffers)),
    m_uniform_cache(std::move(other.m_uniform_cache)) {}

Shader& Shader::operator=(Shader&& other) noexcept {
    if (this == &other) return *this;

    if (m_renderer_id != 0) {
        GLCall(glDeleteProgram(m_renderer_id));
    }
    m_renderer_id = std::exchange(other.m_renderer_id, 0);

    m_vertex_path = std::move(other.m_vertex_path);
    m_fragment_path = std::move(other.m_fragment_path);
    m_geometry_path = std::move(other.m_geometry_path);
    m_vertex_time = other.m_vertex_time;
    m_fragment_time = other.m_fragment_time;
    m_geometry_time = other.m_geometry_time;
    u_uniform_buffers = std::move(other.u_uniform_buffers);
    m_uniform_cache = std::move(other.m_uniform_cache);
    return *this;
}

void Shader::Bind() const {
    GLCall(glUseProgram(m_renderer_id));
}

void Shader::Unbind() const {
    GLCall(glUseProgram(0));
}

bool Shader::GetUniformLocation(const std::string &name, int &location) const {
    if (m_renderer_id == 0) {
        return false;
    }

    if (auto it = m_uniform_cache.find(name); it != m_uniform_cache.end()) {
        location = it->second;
        return location != -1;
    }

    GLCall(location = glGetUniformLocation(m_renderer_id, name.c_str()));
    m_uniform_cache[name] = location;

    if (location == -1) {
        Log::Add(Log::Level::WARNING, k_log_shader, "Uniform '{}' doesn't exist!", name);
        return false;
    }

    return true;
}

void Shader::SetUniform(const std::string &name, bool value) {
    if (int location; GetUniformLocation(name, location)) {
        GLCall(glUniform1i(location, static_cast<int>(value)));
    }
}

void Shader::SetUniform(const std::string &name, int value) {
    if (int location; GetUniformLocation(name, location)) {
        GLCall(glUniform1i(location, value));
    }
}

void Shader::SetUniform(const std::string &name, float value) {
    if (int location; GetUniformLocation(name, location)) {
        GLCall(glUniform1f(location, value));
    }
}

void Shader::SetUniform(const std::string &name, float x, float y, float z) {
    if (int location; GetUniformLocation(name, location)) {
        GLCall(glUniform3f(location, x, y, z));
    }
}

void Shader::SetUniform(const std::string &name, float x, float y, float z, float w) {
    if (int location; GetUniformLocation(name, location)) {
        GLCall(glUniform4f(location, x, y, z, w));
    }
}

void Shader::SetUniform(const std::string &name, const glm::mat4 &value) {
    if (int location; GetUniformLocation(name, location)) {
        GLCall(glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(value)));
    }
}

void Shader::PrintShaderFiles() const {
    Log::Add(Log::Level::DEBUG, k_log_shader, "Shader ID: {}", m_renderer_id);
    Log::Add(Log::Level::DEBUG, k_log_shader, "Vert path: {}", m_vertex_path);
    Log::Add(Log::Level::DEBUG, k_log_shader, "Frag path: {}", m_fragment_path);
    Log::Add(Log::Level::DEBUG, k_log_shader, "Geo path: {}", m_geometry_path);
}

void Shader::BindUniformBuffer(const std::string &block_name, UniformBufferObject *buffer) {
    const auto binding_point = static_cast<GLuint>(k_uniform_blocks.size() + u_uniform_buffers.size());

    if (m_renderer_id != 0) {
        const GLuint block_index = GetUniformBlockIndex(block_name);
        if (block_index == GL_INVALID_INDEX) {
            Log::Add(Log::Level::WARNING, k_log_shader, "Uniform block '{}' doesn't exist!", block_name);
            return;
        }
        // Connect shader block to binding point
        GLCall(glUniformBlockBinding(m_renderer_id, block_index, binding_point));
    }
    u_uniform_buffers.emplace_back(block_name, buffer);
    // Bind the actual buffer to that binding point
    GLCall(glBindBufferBase(GL_UNIFORM_BUFFER, binding_point, buffer->GetId()));
}

GLuint Shader::GetUniformBlockIndex(const std::string &block_name) const {
    GLuint idx;
    GLCall(idx = glGetUniformBlockIndex(m_renderer_id, block_name.c_str()));
    return idx;
}

GLuint Shader::BuildShader() {
    // Record the times before reading, so a save made during the build isn't missed
    UpdateFileTimes();

    const auto compile_file = [](const std::string &path, ShaderType type, GLuint &shader_id) {
        const std::string code = LoadShaderCode(path);
        return !code.empty() && CompileShader(code.c_str(), type, shader_id);
    };

    // Compile every stage even if one fails, so all errors get printed
    GLuint vertex = 0, fragment = 0, geometry = 0;
    const bool is_vert_compiled = compile_file(m_vertex_path, ShaderType::VERTEX, vertex);
    const bool is_frag_compiled = compile_file(m_fragment_path, ShaderType::FRAGMENT, fragment);
    const bool is_geometry_ok = m_geometry_path.empty() ||
                                compile_file(m_geometry_path, ShaderType::GEOMETRY, geometry);

    // Linking
    GLuint program_id = 0;
    if (is_vert_compiled && is_frag_compiled && is_geometry_ok) {
        GLCall(program_id = glCreateProgram());
        GLCall(glAttachShader(program_id, vertex));
        GLCall(glAttachShader(program_id, fragment));
        if (geometry != 0) {
            GLCall(glAttachShader(program_id, geometry));
        }
        GLCall(glLinkProgram(program_id));

        GLint success;
        GLCall(glGetProgramiv(program_id, GL_LINK_STATUS, &success));
        if (!success) {
            char info_log[512];
            GLCall(glGetProgramInfoLog(program_id, 512, nullptr, info_log));
            Log::Add(Log::Level::ERROR, k_log_shader, "SHADER::PROGRAM::LINKING_FAILED\n{}", info_log);
            GLCall(glDeleteProgram(program_id));
            program_id = 0;
        }
    }

    if (program_id != 0) {
        for (const auto& [name, binding_point] : k_uniform_blocks) {
            GLuint index;
            GLCall(index = glGetUniformBlockIndex(program_id, name));
            if (index != GL_INVALID_INDEX) {
                GLCall(glUniformBlockBinding(program_id, index, binding_point));
            }
        }
    }

    // The shaders are linked into the program now; deleting 0 is ignored
    GLCall(glDeleteShader(vertex));
    GLCall(glDeleteShader(fragment));
    GLCall(glDeleteShader(geometry));

    return program_id;
}

std::string Shader::LoadShaderCode(const std::string &file_path) {
    std::ifstream shader_file;
    shader_file.exceptions(std::ifstream::failbit | std::ifstream::badbit);

    try {
        shader_file.open(file_path); // open file
        std::stringstream shader_stream;
        shader_stream << shader_file.rdbuf(); // read files' buffer contents into streams
        return shader_stream.str(); // convert stream into string
    } catch (const std::ifstream::failure &e) {
        Log::Add(Log::Level::ERROR, k_log_shader, "SHADER::FILE_NOT_SUCCESSFULLY_READ: {}\n{}", file_path, e.what());
        return "";
    }
}

bool Shader::CompileShader(const char *shader_code, ShaderType shader_type, GLuint &shader_id) {
    GLuint temp = 0;
    GLCall(temp = glCreateShader(static_cast<GLenum>(shader_type)));
    GLCall(glShaderSource(temp, 1, &shader_code, nullptr));
    GLCall(glCompileShader(temp));

    GLint success;
    GLCall(glGetShaderiv(temp, GL_COMPILE_STATUS, &success));
    if (!success) {
        char info_log[512];
        GLCall(glGetShaderInfoLog(temp, 512, nullptr, info_log));
        Log::Add(Log::Level::ERROR, k_log_shader, "SHADER::{}::COMPILATION_FAILED\n{}", StageName(shader_type), info_log);
        GLCall(glDeleteShader(temp));
        return false;
    }

    shader_id = temp;
    return true;
}

void Shader::ApplyUniformBlockBindings() {
    for (GLuint binding_point = 0; binding_point < u_uniform_buffers.size(); ++binding_point) {
        const std::string &block_name = u_uniform_buffers[binding_point].first;

        const GLuint block_index = GetUniformBlockIndex(block_name);
        if (block_index == GL_INVALID_INDEX) {
            Log::Add(Log::Level::WARNING, k_log_shader, "Uniform block '{}' doesn't exist!", block_name);
            continue;
        }
        GLCall(glUniformBlockBinding(m_renderer_id, block_index, static_cast<GLuint>(k_uniform_blocks.size()) + binding_point));
    }
}

void Shader::UpdateFileTimes() {
    std::error_code ec;
    auto current_file_time = std::filesystem::last_write_time(m_vertex_path, ec);
    if (!ec && current_file_time > m_vertex_time) {
        m_vertex_time = current_file_time;
    }
    current_file_time = std::filesystem::last_write_time(m_fragment_path, ec);
    if (!ec && current_file_time > m_fragment_time) {
        m_fragment_time = current_file_time;
    }
    if (!m_geometry_path.empty()) {
        current_file_time = std::filesystem::last_write_time(m_geometry_path, ec);
        if (!ec && current_file_time > m_geometry_time) {
            m_geometry_time = current_file_time;
        }
    }
}
