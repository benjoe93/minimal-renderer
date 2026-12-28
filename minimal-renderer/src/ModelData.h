#pragma once
#include <vector>
#include <unordered_map>
#include <memory>
#include <string>

#include <assimp/scene.h>

#include "Mesh.h"

struct TextureData {
    std::string uniform_name;
    std::string filepath;
};

class ModelData {
private:
    std::vector<std::unique_ptr<Mesh>> m_meshes;
    std::unordered_map<uint32_t, std::vector<TextureData>> m_texture_mapping;
    std::string m_directory;

    void LoadModelData(const std::string& path);
    void ProcessNode(const aiNode* node, const aiScene* scene);
    std::unique_ptr<Mesh> ProcessMesh(const aiMesh* mesh, const aiScene* scene);
    std::string GetTexturePath(const aiMaterial* ai_material, aiTextureType type) const;

public:
    explicit ModelData(const std::string& path);

    const std::vector<std::unique_ptr<Mesh>>& GetMeshes() const { return m_meshes; }
    const std::unordered_map<uint32_t, std::vector<TextureData>>& GetTextureSlots() const { return m_texture_mapping; }
};


