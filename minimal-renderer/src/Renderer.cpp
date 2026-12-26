#include "Material.h"
#include "Model.h"
#include "VertexArray.h"
#include "IndexBuffer.h"
#include "Shader.h"
#include "Camera.h"
#include "UniformBlocks.h"

#include "Renderer.h"
#include "Log.h"

constexpr Log::Group k_log_renderer{"Renderer"};

namespace {
    void APIENTRY OnGLDebugMessage(GLenum /*source*/, GLenum /*type*/, GLuint id, GLenum severity,
                                   GLsizei length, const GLchar* message, const void* /*user_param*/) {
        Log::Level level = Log::Level::DEBUG;
        switch (severity) {
            case GL_DEBUG_SEVERITY_HIGH: level = Log::Level::ERROR;
                break;
            case GL_DEBUG_SEVERITY_MEDIUM: level = Log::Level::WARNING;
                break;
            case GL_DEBUG_SEVERITY_LOW: level = Log::Level::INFO;
                break;
        }
        Log::Add(level, GLDebug::k_log_opengl, "({}) {}", id,
                 std::string_view(message, static_cast<size_t>(length)));
        if (severity == GL_DEBUG_SEVERITY_HIGH) __debugbreak();
    }
}

void GLDebug::EnableDebugOutput() {
    GLint flags = 0;
    glGetIntegerv(GL_CONTEXT_FLAGS, &flags);
    if (!(flags & GL_CONTEXT_FLAG_DEBUG_BIT)) {
        Log::Add(Log::Level::WARNING, k_log_opengl, "No debug context, debug output disabled");
        return;
    }

    glEnable(GL_DEBUG_OUTPUT);
    glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS); // run on the calling thread, inside the failing call
    glDebugMessageCallback(OnGLDebugMessage, nullptr);
    // drop notification spam (e.g. buffer memory placement info)
    glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DEBUG_SEVERITY_NOTIFICATION, 0, nullptr, GL_FALSE);
}

namespace {
    // CPU copy of the per-frame uniform block: camera data every shader can share.
    // Must match the std140 block in the shaders, in member order and size.
    // camera_position is a vec4 because std140 aligns a vec3 like a vec4; w is unused.
    struct FrameData {
        glm::mat4 view;
        glm::mat4 projection;
        glm::vec4 camera_position;
    };

    static_assert(sizeof(FrameData) == 144);
}


Renderer::Renderer() {
    // Set default state
    ResetState();
    // Log OpenGL stats
#ifndef NDEBUG
    Log::Add(Log::Level::INFO, k_log_renderer, "OpenGL Version: {}",
             reinterpret_cast<const char*>(glGetString(GL_VERSION)));
    Log::Add(Log::Level::INFO, k_log_renderer, "GLSL Version: {}",
             reinterpret_cast<const char*>(glGetString(GL_SHADING_LANGUAGE_VERSION)));
    Log::Add(Log::Level::INFO, k_log_renderer, "OpenGL Driver Vendor: {}",
             reinterpret_cast<const char*>(glGetString(GL_VENDOR)));
    Log::Add(Log::Level::INFO, k_log_renderer, "OpenGL Renderer: {}",
             reinterpret_cast<const char*>(glGetString(GL_RENDERER)));
    Log::Add(Log::Level::INFO, k_log_renderer, "Max vertex attribs: {}", GetMaxVertexAttribs());
#endif
}

Renderer& Renderer::Get() {
    static auto m_instance = Renderer();
    return m_instance;
}

void Renderer::Clear(GLbitfield bits) const {
    glClear(bits);
}

void Renderer::Tick(double current_time) {
    // If m_last_frame hasn't been set yet, initialize it
    if (m_last_frame == 0.0) {
        m_last_frame = current_time;
    }

    double frame_time = current_time - m_last_frame;

    // Cap the delta time to 0.1s (10 FPS) to prevent
    // physics "explosions" after a hang or pause.
    if (frame_time > 0.1) {
        frame_time = 0.1;
    }

    m_delta_time = frame_time;
    m_last_frame = current_time;
}

#pragma region DrawFunctions
void Renderer::Draw(const VertexArray& vao, const IndexBuffer& ebo, Material* material) const {
    material->Bind();
    vao.Bind();
    glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(ebo.GetCount()), GL_UNSIGNED_INT, nullptr);
}

void Renderer::Draw(const VertexArray& vao, int count, Material* material) const {
    material->Bind();
    vao.Bind();
    glDrawArrays(GL_TRIANGLES, 0, count);
}

void Renderer::Draw(Model& obj) {
    for (auto& mesh : obj.GetMeshes()) {
        Material* material = obj.GetMaterialForMesh(mesh.get());

        if (material) {
            material->Bind();
            mesh->GetVertexArray().Bind();
            glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(mesh->GetIndexBuffer().GetCount()), GL_UNSIGNED_INT, nullptr);
            material->Unbind();
        }
    }
}

void Renderer::ResetState() {
    SetBlending(true);
    SetBlendFunction(BlendFunc::SRC_ALPHA, BlendFunc::ONE_MINUS_SRC_ALPHA);
    SetBlendEquation(BlendEquation::ADD);

    SetDepthTest(true);
    SetDepthFunction(TestingFunc::LESS);
    glDepthMask(GL_TRUE);

    SetStencilTest(true);
    SetStencilFunction(TestingFunc::ALWAYS, 0, 0xFF);
    SetStencilOperation(StencilOp::KEEP, StencilOp::KEEP, StencilOp::KEEP);
    SetStencilMask(0xFF);

    SetFaceCulling(true);
    SetFaceCullingMode(FaceCullMode::BACK);
    SetFrontFace(FrontFace::CCW);

    SetWireframeRender(false);

    SetBackgroundColor({0.1f, 0.1f, 0.1f, 1.0f});
}
#pragma endregion

#pragma region RenderSettings
void Renderer::SetBlending(bool enabled) {
    m_blending = enabled;

    if (enabled) {
        glEnable(GL_BLEND);
    } else {
        glDisable(GL_BLEND);
    }
}

void Renderer::SetDepthTest(bool enabled) {
    m_depth_buffer = enabled;

    if (enabled) {
        glEnable(GL_DEPTH_TEST);
    } else {
        glDisable(GL_DEPTH_TEST);
    }
}

void Renderer::SetFaceCulling(bool enabled) {
    m_face_culling = enabled;

    if (enabled) {
        glEnable(GL_CULL_FACE);
    } else {
        glDisable(GL_CULL_FACE);
    }
}

void Renderer::SetStencilTest(bool enabled) {
    m_stencil_buffer = enabled;

    if (enabled) {
        glEnable(GL_STENCIL_TEST);
    } else {
        glDisable(GL_STENCIL_TEST);
    }
}

void Renderer::SetWireframeRender(bool enabled) {
    m_wireframe = enabled;

    if (enabled) {
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    } else {
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    }
}

void Renderer::SetDepthFunction(TestingFunc function) {
    glDepthFunc(static_cast<GLenum>(function));
}

void Renderer::SetStencilFunction(TestingFunc function, int reference_value, unsigned int bit_mask) {
    glStencilFunc(static_cast<GLenum>(function), reference_value, bit_mask);
}

void Renderer::SetStencilMask(unsigned int bit_mask) {
    glStencilMask(bit_mask);
}

void Renderer::SetStencilOperation(StencilOp stencil_fail, StencilOp depth_fail, StencilOp pass) {
    glStencilOp(static_cast<GLenum>(stencil_fail), static_cast<GLenum>(depth_fail), static_cast<GLenum>(pass));
}

void Renderer::SetBlendFunction(BlendFunc src_factor, BlendFunc dst_factor) {
    glBlendFunc(static_cast<GLenum>(src_factor), static_cast<GLenum>(dst_factor));
}

void Renderer::SetBlendEquation(BlendEquation eq) {
    glBlendEquation(static_cast<GLenum>(eq));
}

void Renderer::SetFaceCullingMode(FaceCullMode mode) {
    glCullFace(static_cast<GLenum>(mode));
}

void Renderer::SetFrontFace(FrontFace mode) {
    glFrontFace(static_cast<GLenum>(mode));
}

void Renderer::SetBackgroundColor(const glm::vec4& new_color) {
    m_background_color = new_color;
    glClearColor(new_color.r, new_color.g, new_color.b, new_color.a);
}
#pragma endregion

GLint Renderer::GetMaxVertexAttribs() const {
    GLint nrAttr;
    glGetIntegerv(GL_MAX_VERTEX_ATTRIBS, &nrAttr);
    return nrAttr;
}

// Creates the per-frame buffer. Call once, after GLAD has loaded.
// SetRange attaches it to binding point 0 once; that binding is global and outlives scene switches.
void Renderer::Init() {
    m_frame_buffer = std::make_unique<UniformBufferObject>(sizeof(FrameData));
    m_frame_buffer->SetRange(k_frame_data_block.binding_point, 0, sizeof(FrameData));
}

// Deletes the buffer while the context still exists (call before glfwTerminate).
void Renderer::Shutdown() {
    m_frame_buffer.reset();
}

// Writes one camera's view, projection and position into the buffer.
// Everything drawn afterwards sees these values, so call it again when the view changes (e.g. a mirror pass).
void Renderer::UploadCamera(const Camera& camera) {
    const FrameData data{
        .view = camera.GetViewMatrix(),
        .projection = camera.GetProjectionMatrix(),
        .camera_position = glm::vec4(camera.GetPosition(), 1.0)
    };
    m_frame_buffer->Store(data);
}
