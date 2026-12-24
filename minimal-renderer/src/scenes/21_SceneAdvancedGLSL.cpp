#include <map>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "vendor/imgui/imgui.h"

#include "Camera.h"
#include "Texture.h"
#include "Material.h"
#include "Model.h"

#include "21_SceneAdvancedGLSL.h"

#include "SceneRegistry.h"

// Resources
constexpr const char* k_box = "resources/models/box.fbx";
constexpr const char* k_vert_path = "resources/shaders/03_AdvancedOpenGL/06_Advanced_GLSL/uniform_buffer_obj.vert";
constexpr const char* k_frag_path = "resources/shaders/03_AdvancedOpenGL/06_Advanced_GLSL/uniform_buffer_obj.frag";

SceneAdvancedGLSL::SceneAdvancedGLSL()
    : Scene(StaticName())
{
    auto make_material = [&](const glm::vec3 &color) {
        auto material = std::make_shared<Material>(k_vert_path, k_frag_path);
        material->SetUniform("color", color);
        return material;
    };


    // Models
    auto box0 = new Model(k_box, Transform(glm::vec3(-0.75f,  0.75f, -1.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.0f)));
    auto box1 = new Model(k_box, Transform(glm::vec3( 0.75f,  0.75f, -1.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.0f)));
    auto box2 = new Model(k_box, Transform(glm::vec3(-0.75f, -0.75f, -1.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.0f)));
    auto box3 = new Model(k_box, Transform(glm::vec3( 0.75f, -0.75f, -1.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.0f)));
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