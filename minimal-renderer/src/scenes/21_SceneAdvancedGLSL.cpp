#include <map>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "vendor/imgui/imgui.h"

#include "Camera.h"
#include "Texture.h"
#include "Material.h"
#include "Model.h"
#include "ResourceManager.h"

#include "21_SceneAdvancedGLSL.h"

#include "SceneRegistry.h"

SceneAdvancedGLSL::SceneAdvancedGLSL()
    : Scene(StaticName())
{
    // create the buffer
    m_uniform_buffer = std::make_unique<UniformBufferObject>(2 * sizeof(glm::mat4));
    // define the range of the buffer that links to a uniform binding point
    m_uniform_buffer->SetRange(0, 0, 2 * sizeof(glm::mat4));

    // Resources
    std::string plane = "resources/models/plane.fbx";
    std::string box = "resources/models/box.fbx";

    std::string vert_path = "resources/shaders/03_AdvancedOpenGL/06_Advanced_GLSL/uniform_buffer_obj.vert";
    std::string frag_path = "resources/shaders/03_AdvancedOpenGL/06_Advanced_GLSL/uniform_buffer_obj.frag";

    auto make_material = [&](const glm::vec3 &color) {
        auto material = std::make_shared<Material>(vert_path, frag_path);
        material->SetUniform("color", color);
        material->AddUniformBuffer("matrices", m_uniform_buffer.get());
        return material;
    };


    // Models
    auto box0 = new Model(box, Transform(glm::vec3(-0.75f,  0.75f, -1.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.0f)));
    auto box1 = new Model(box, Transform(glm::vec3( 0.75f,  0.75f, -1.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.0f)));
    auto box2 = new Model(box, Transform(glm::vec3(-0.75f, -0.75f, -1.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.0f)));
    auto box3 = new Model(box, Transform(glm::vec3( 0.75f, -0.75f, -1.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.0f)));
    box0->SetMaterialSlot(0, make_material({1.0f, 0.0f, 0.0f}));
    box1->SetMaterialSlot(0, make_material({0.0f, 1.0f, 0.0f}));
    box2->SetMaterialSlot(0, make_material({0.0f, 0.0f, 1.0f}));
    box3->SetMaterialSlot(0, make_material({1.0f, 1.0f, 0.0f}));

    m_objects.push_back(box0);
    m_objects.push_back(box1);
    m_objects.push_back(box2);
    m_objects.push_back(box3);
}

SceneAdvancedGLSL::~SceneAdvancedGLSL()
{
    for (Model* model : m_objects) {
        delete model;
    }
    m_objects.clear();
}

void SceneAdvancedGLSL::OnUpdate(double delta_time)
{
    Renderer::Get().SetBackgroundColor(glm::vec4(0.1f, 0.1f, 0.1f, 1.0f));
    Camera& cam = AppState::Get().GetActiveCamera();

    const glm::mat4 projection = cam.GetProjectionMatrix();
    const glm::mat4 view = cam.GetViewMatrix();

    // set projection and view once per frame, so the projection follows the viewport's aspect ratio
    m_uniform_buffer->Bind();
    m_uniform_buffer->StoreData(0, sizeof(glm::mat4), glm::value_ptr(projection));
    m_uniform_buffer->StoreData(sizeof(glm::mat4), sizeof(glm::mat4), glm::value_ptr(view));
    m_uniform_buffer->Unbind();

    // objects
    for (auto& obj : m_objects)
    {
        for (Material* mat : obj->GetAllMaterials()) {
            mat->SetUniform("model", obj->GetModelMatrix());
        }
    }
}

void SceneAdvancedGLSL::OnRender()
{
    for (auto& obj : m_objects)
        Renderer::Get().Draw(*obj);
}

REGISTER_SCENE(SceneAdvancedGLSL);