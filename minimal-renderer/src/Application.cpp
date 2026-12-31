/**
 * Main entry point of the application. Handles:
 * - setting up the environment
 * - the main loop
 * - shut down
 */

#include <algorithm>
#include <filesystem>
#include <GLAD/glad.h>
#include <GLFW/glfw3.h>
#include "vendor/imgui/imgui.h"

#include "Renderer.h"
#include "Camera.h"
#include "ui/EditorUI.h"
#include "Log.h"
#include "ResourceManager.h"
#include "SceneRegistry.h"
#include "Viewport.h"

constexpr Log::Group k_log_application{"Application"};
constexpr const char* k_window_title{"LearnOpenGL"};

constexpr int k_window_width = 1280;
constexpr int k_window_height = 720;
constexpr float k_mouse_sensitivity = 0.1f;
constexpr float k_scroll_speed_factor = 5.0f;

/* glfw: whenever the window size changed(by OS or user resize) this callback function executes */
void FramebufferSizeCallback(GLFWwindow* window, int width, int height);

/* process all input : query GLFW whether relevant keys are pressed / released this frame and react accordingly */
void ProcessInput(GLFWwindow* window);

/* process mouse movement input */
void MouseCallback(GLFWwindow* window, double xpos, double ypos);

/* process mouse scroll input */
void ScrollCallback(GLFWwindow* window, double x_offset, double y_offset);

/* Update window title */
void UpdateWindowTitle(GLFWwindow* window, const std::string& scene_name, double delta_time);

int main() {
    // Capture the launch directory BEFORE the chdir below, so imgui.ini stays next to the exe/launch dir
    // instead of ending up in the source tree. Must be static: ImGui's IniFilename stores only the raw
    // const char* (no copy), so the string has to outlive ImGui.
    static const std::string k_ini_path = (std::filesystem::current_path() / "imgui.ini").string();

    // Make relative resource paths (e.g. "resources/shaders/...") resolve regardless of where the exe is launched
    // from. RESOURCE_DIR is a compile-time define pointing at the resources folder; its parent is the project root.
    // Note: a trailing slash in RESOURCE_DIR would make parent_path() return the folder itself.
    std::filesystem::current_path(std::filesystem::path(RESOURCE_DIR).parent_path());

    // GLFW: init& config
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, true);

    // GLFW: create a window and its OpenGL context
    GLFWwindow* window = glfwCreateWindow(k_window_width, k_window_height, k_window_title, nullptr, nullptr);
    if (!window) {
        Log::Add(Log::Level::ERROR, k_log_application, "Failed to create GLFW window");
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    // Bind input callbacks
    glfwSetFramebufferSizeCallback(window, FramebufferSizeCallback); // window resizing callback
    glfwSetCursorPosCallback(window, MouseCallback); // mouse position callback
    glfwSetScrollCallback(window, ScrollCallback); // mouse scroll callback

    // GLAD: load all OpenGL function pointers
    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress))) {
        Log::Add(Log::Level::ERROR, k_log_application, "Failed to initialize GLAD");
        return -1;
    }

#ifndef NDEBUG
    GLDebug::EnableDebugOutput();
#endif

    ResourceManager::Init();

    EditorUI editor_ui;
    editor_ui.Init(window);
    ImGui::GetIO().IniFilename = k_ini_path.c_str();
    auto viewport = std::make_unique<Viewport>();
    AppState::Get().SetViewport(viewport.get());

#ifndef NDEBUG
    // Test scene registration
    auto scene_names = SceneRegistry::Get().GetSceneNames();
    Log::Add(Log::Level::INFO, k_log_application, "Registered scenes: {}", scene_names.size());
#endif

    Camera cam(0, glm::vec3(0.0f, 0.0f, 3.0f));
    auto& renderer = Renderer::Get();
    renderer.Init(); // create the renderer's GL resources (needs GLAD loaded)
    AppState::Get().RegisterCamera(cam);
    AppState::Get().SetActiveCamera(cam.GetId());
    glfwSetWindowUserPointer(window, &renderer);

    std::unique_ptr<Scene> current_scene = SceneRegistry::Get().CreateScene("00_ClearColor");

    /* RENDER LOOP */
    while (!glfwWindowShouldClose(window)) {
        // render
        renderer.Tick(glfwGetTime());

        // hot-reload shaders
        ResourceManager::Get().ReloadChangedShaders(renderer.GetDeltaTime());

        editor_ui.BeginFrame();
        editor_ui.Render(); // Menu bar and docking

        // update aspect ratio
        AppState::Get().GetActiveCamera().SetAspectRatio(static_cast<float>(viewport->GetWidth()) / static_cast<float>(viewport->GetHeight()));

        // Handle scene switching from menu
        std::string requested_scene = editor_ui.GetRequestedScene();
        if (!requested_scene.empty()) {
            current_scene.reset(); // destroy the old scene
            renderer.ResetState(); // restore defaults
            current_scene = SceneRegistry::Get().CreateScene(requested_scene); // constructor can now override them
            editor_ui.ClearSceneRequest();
            AppState::Get().GetActiveCamera().Reset();
        }

        ProcessInput(window);

        if (current_scene) {
            UpdateWindowTitle(window, current_scene->GetSceneName(), renderer.GetDeltaTime());

            viewport->Bind(); // render to framebuffer instead of screen
            renderer.Clear(); // clear the framebuffer

            current_scene->OnUpdate(renderer.GetDeltaTime());
            // after OnUpdate, so camera changes made there are included
            renderer.UploadCamera(AppState::Get().GetActiveCamera());
            current_scene->OnRender();

            viewport->Unbind(); // back to screen
            editor_ui.DrawDetails(*current_scene);
        }

        viewport->RenderImGuiWindow();
        Log::Draw();
        editor_ui.EndFrame();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Cleanup
    current_scene.reset();
    viewport.reset();
    editor_ui.Shutdown();

    renderer.Shutdown(); // free GL resources while the context is alive
    ResourceManager::Shutdown();

    /* glfw: terminate, clearing all previously allocated GLFW resources */
    glfwTerminate();
    return 0;
}

void UpdateWindowTitle(GLFWwindow* window, const std::string& scene_name, const double delta_time) {
    char title[200];
    const double fps = 1.0 / delta_time;
    const double frame_time = delta_time * 1000.0;
    snprintf(title, sizeof(title), "%s / %s - FPS: %.1f | Frame: %.2fms", k_window_title, scene_name.c_str(), fps,
             frame_time);
    glfwSetWindowTitle(window, title);
}

void FramebufferSizeCallback(GLFWwindow* window, const int width, const int height) {
    const auto renderer = static_cast<Renderer*>(glfwGetWindowUserPointer(window));
    glViewport(0, 0, width, height);
    AppState::Get().SetScreenSize(width, height);
}

void ProcessInput(GLFWwindow* window) {
    const auto renderer = static_cast<Renderer*>(glfwGetWindowUserPointer(window));
    Camera& cam = AppState::Get().GetActiveCamera();

    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS && AppState::Get().GetCursorEnabled()) {
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
        AppState::Get().SetCursorState(CursorState::DISABLED);
    }
    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_RELEASE && !AppState::Get().GetCursorEnabled()) {
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
        AppState::Get().SetCursorState(CursorState::ENABLED);
    }

    // Exit
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, true);
    }

    // Move forward
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS && !AppState::Get().GetCursorEnabled()) {
        cam.MoveFwd(renderer->GetDeltaTime());
    }
    // Move backward
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS && !AppState::Get().GetCursorEnabled()) {
        cam.MoveBwd(renderer->GetDeltaTime());
    }
    // Move left
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS && !AppState::Get().GetCursorEnabled()) {
        cam.MoveLeft(renderer->GetDeltaTime());
    }
    // Move right
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS && !AppState::Get().GetCursorEnabled()) {
        cam.MoveRight(renderer->GetDeltaTime());
    }
    // Move down
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS && !AppState::Get().GetCursorEnabled()) {
        cam.MoveDown(renderer->GetDeltaTime());
    }
    // Move up
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS && !AppState::Get().GetCursorEnabled()) {
        cam.MoveUp(renderer->GetDeltaTime());
    }
}

void MouseCallback(GLFWwindow* window, double xpos, double ypos) {
    Camera& cam = AppState::Get().GetActiveCamera();

    if (AppState::Get().GetCursorEnabled()) {
        AppState::Get().SetCursorLastPosition(static_cast<int>(xpos), static_cast<int>(ypos));
    }

    const float last_x = AppState::Get().GetCursorLastPosition().x;
    const float last_y = AppState::Get().GetCursorLastPosition().y;
    const float x_offset = (static_cast<float>(xpos) - last_x) * k_mouse_sensitivity;
    const float y_offset = (static_cast<float>(ypos) - last_y) * k_mouse_sensitivity;

    AppState::Get().SetCursorLastPosition(static_cast<int>(xpos), static_cast<int>(ypos));

    cam.SetYaw(cam.GetYaw() + x_offset);
    cam.SetPitch(std::clamp(cam.GetPitch() + -1.0f * y_offset, -89.0f, 89.0f));
    cam.UpdateRotation();
}

void ScrollCallback(GLFWwindow* window, double x_offset, double y_offset) {
    Camera& cam = AppState::Get().GetActiveCamera();
    cam.SetSpeed(std::clamp(cam.GetSpeed() + static_cast<float>(y_offset) / k_scroll_speed_factor, 0.1f, 10.0f));
}
