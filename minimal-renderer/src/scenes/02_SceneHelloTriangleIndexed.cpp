#include <iostream>
#include <glad/glad.h>
#include <vendor/imgui/imgui.h>

#include "02_SceneHelloTriangleIndexed.h"

#include "SceneRegistry.h"
#include "Log.h"


static float vertices[] = {
     0.5f,  0.5f, 0.0f,  // top right
     0.5f, -0.5f, 0.0f,  // bottom right
    -0.5f, -0.5f, 0.0f,  // bottom left
    -0.5f,  0.5f, 0.0f   // top left 
};
static unsigned int indices[] = {  // note that we start from 0!
    3, 1, 0,  // first Triangle
    3, 2, 1   // second Triangle
};

// shaders
static auto vertexShaderSource =    "#version 330 core\n"
                                    "layout (location = 0) in vec3 aPos;\n"
                                    "void main()\n"
                                    "{\n"
                                    "   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
                                    "}\0";
static auto fragmentShaderSource =  "#version 330 core\n"
                                    "out vec4 FragColor;\n"
                                    "void main()\n"
                                    "{\n"
                                    "   FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n"
                                    "}\n\0";

SceneHelloTriangleIdx::SceneHelloTriangleIdx()
        : Scene(StaticName())
{
    // shader setup
    // vertex shader
    m_vertex_shader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(m_vertex_shader, 1, &vertexShaderSource, nullptr);
    glCompileShader(m_vertex_shader);
    // check for shader compile errors
    int success;
    char infoLog[512];
    glGetShaderiv(m_vertex_shader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(m_vertex_shader, 512, nullptr, infoLog);
        Log::Add(Log::Level::ERROR, k_log_group, "SHADER::VERTEX::COMPILATION_FAILED\n{}", infoLog);
    }
    // fragment shader
    m_fragment_shader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(m_fragment_shader, 1, &fragmentShaderSource, nullptr);
    glCompileShader(m_fragment_shader);
    // check for shader compile errors
    glGetShaderiv(m_fragment_shader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(m_fragment_shader, 512, nullptr, infoLog);
        Log::Add(Log::Level::ERROR, k_log_group, "SHADER::FRAGMENT::COMPILATION_FAILED\n{}", infoLog);
    }
    // link shaders
    m_shader_program = glCreateProgram();
    glAttachShader(m_shader_program, m_vertex_shader);
    glAttachShader(m_shader_program, m_fragment_shader);
    glLinkProgram(m_shader_program);
    // check for linking errors
    glGetProgramiv(m_shader_program, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(m_shader_program, 512, nullptr, infoLog);
        Log::Add(Log::Level::ERROR, k_log_group, "SHADER::PROGRAM::LINKING_FAILED\n{}", infoLog);
    }
    glDeleteShader(m_vertex_shader);
    glDeleteShader(m_fragment_shader);

    // geometry setup
    glGenVertexArrays(1, &m_vao); // vertex array object
    glGenBuffers(1, &m_vbo);      // vertex buffer object
    glGenBuffers(1, &m_ebo);      // element buffer object
    // bind the Vertex Array Object first, then bind and set vertex buffer(s), and then configure vertex attributes(s).
    glBindVertexArray(m_vao);

    // bind and provide data to vbo
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // bind and provide data to ebo
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // linking vertex attribs
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);
    glEnableVertexAttribArray(0);

    // note that this is allowed, the call to glVertexAttribPointer registered VBO as the vertex attribute's bound vertex buffer object so afterward we can safely unbind
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void SceneHelloTriangleIdx::OnUpdate(double delta_time) { }

void SceneHelloTriangleIdx::OnRender()
{
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    // draw first triangle
    glUseProgram(m_shader_program);
    glBindVertexArray(m_vao);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}

void SceneHelloTriangleIdx::OnImGuiRender() { }

REGISTER_SCENE(SceneHelloTriangleIdx);