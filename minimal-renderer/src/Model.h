#pragma once
#include <memory>
#include <unordered_map>
#include <vector>

#include "Entity.h"
#include "Mesh.h"
#include "Types.h"

class ModelData;
class Mesh;
class Material;
class Texture2D;


/**
 * A set of meshes sharing one transform, loaded from a file with Assimp or built from existing meshes.
 * Materials are assigned per slot. The file's node transforms are not applied.
 */
class Model : public Entity
{
private:
    std::vector<Mesh*> m_meshes;
    std::vector<std::unique_ptr<Mesh>> m_owned_meshes;

    std::unordered_map<uint32_t, std::shared_ptr<Material> > m_material_slots;

public:
    Model(const std::string& path, const Transform& transform = Transform());
    Model(std::vector<std::unique_ptr<Mesh>> meshes, const Transform& transform = Transform());

    const std::vector<Mesh*>& GetMeshes() const { return m_meshes; }

    // Material slot management
    void SetMaterialSlot(uint32_t slot_id, std::shared_ptr<Material> material);
    Material* GetMaterialSlot(uint32_t slot_id) const;
    bool HasMaterialSlot(uint32_t slot_id) const;

    // Get all materials used by this model
    std::vector<Material*> GetAllMaterials() const;

    //Get material for a specific mesh
    Material* GetMaterialForMesh(const Mesh* mesh) const;

};

