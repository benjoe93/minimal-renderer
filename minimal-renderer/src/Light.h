#pragma once
#include "Entity.h"
#include "Model.h"
#include "Renderer.h"
#include "Types.h"


class Material;

/**
 * Base class for lights: position and ambient/diffuse/specular colors, plus a small quad that marks
 * the light in the scene. Scenes upload the light values to their shaders themselves.
 */
class Light : public Entity
{
protected:
    glm::vec3 m_ambient;
    glm::vec3 m_diffuse;
    glm::vec3 m_specular;

    std::unique_ptr<Model> m_editor_model;

public:
    Light(const Transform& transform, const glm::vec3& ambient, const glm::vec3& diffuse, const glm::vec3& specular);
    virtual ~Light();

    virtual void Update(const glm::mat4& projection, const glm::mat4& camera_view);

    const glm::vec3& GetAmbient() const { return m_ambient; }
    const glm::vec3& GetDiffuse() const { return m_diffuse; }
    const glm::vec3& GetSpecular() const { return m_specular; }
    Model& GetEditorModel() const {return *m_editor_model.get(); }

    void SetAmbient(const glm::vec3& new_ambient) { m_ambient = new_ambient; }
    void SetDiffuse(const glm::vec3& new_diffuse) { m_diffuse = new_diffuse; }
    void SetSpecular(const glm::vec3& new_specular) { m_specular = new_specular; }

    void Inspect() override;

};