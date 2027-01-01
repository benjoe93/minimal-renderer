#include <ranges>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>

#include "Model.h"
#include "Log.h"
#include "Material.h"
#include "ModelData.h"
#include "ResourceManager.h"
#include "ui/Inspector.h"

constexpr const char* k_default_vert_path = "resources/shaders/02_LoadingMesh/object.vert";
constexpr const char* k_default_frag_path = "resources/shaders/02_LoadingMesh/object.frag";

constexpr Log::Group k_log_model{"Model"};

Model::Model(const std::string& path, const Transform& transform)
    : Entity(transform) {
    // load data from file
    const auto* model_data = ResourceManager::Get().GetModelData(path);

    for (const auto& mesh : model_data->GetMeshes()) {
        m_meshes.push_back(mesh.get());
    }

    // assign materials
    for (const auto& [slot_id, texture_data] : model_data->GetTextureSlots()) {
        auto [element, inserted] = m_material_slots.emplace(
            slot_id,
            std::make_shared<Material>(
                k_default_vert_path,
                k_default_frag_path
            )
        );

        const auto material = element->second.get();
        for (const auto& [uniform_name, filepath] : texture_data) {
            material->AddTexture2D(filepath, uniform_name);
        }
    }
}

Model::Model(std::vector<std::unique_ptr<Mesh> > meshes, const Transform& transform)
    : Entity(transform),
      m_owned_meshes(std::move(meshes)) {
    for (const auto& mesh : m_owned_meshes) {
        m_meshes.push_back(mesh.get());
    }
}

void Model::SetMaterialSlot(const uint32_t slot_id, std::shared_ptr<Material> material) {
    m_material_slots[slot_id] = std::move(material);
}

Material* Model::GetMaterialSlot(const uint32_t slot_id) const {
    if (const auto it = m_material_slots.find(slot_id); it != m_material_slots.end()) {
        return it->second.get();
    }
    return nullptr; // Or return default material
}

bool Model::HasMaterialSlot(const uint32_t slot_id) const {
    return m_material_slots.contains(slot_id);
}

Material* Model::GetMaterialForMesh(const Mesh* mesh) const {
    return GetMaterialSlot(mesh->GetMaterialSlotId());
}

std::vector<Material*> Model::GetAllMaterials() const {
    std::vector<Material*> materials;
    materials.reserve(m_material_slots.size());


    for (const auto& material : m_material_slots | std::views::values) {
        materials.push_back(material.get());
    }

    return materials;
}
