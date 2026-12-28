#include "ModelData.h"

#include "assimp/Importer.hpp"
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include "Log.h"

constexpr Log::Group k_log_model_data{"ModelData"};

void ModelData::LoadModelData(const std::string& path) {
    Assimp::Importer importer;
    const aiScene* scene = importer.ReadFile(path,
                                             aiProcess_Triangulate |
                                             aiProcess_FlipUVs |
                                             aiProcess_GenNormals | // Generate normals if missing
                                             aiProcess_OptimizeMeshes | // Merge small meshes
                                             aiProcess_JoinIdenticalVertices // Reduce duplicate vertices
    );

    if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode) {
        Log::Add(Log::Level::ERROR, k_log_model_data, "ASSIMP::{}", importer.GetErrorString());
        return;
    }

    m_directory = path.substr(0, path.find_last_of('/'));
    m_meshes.reserve(scene->mNumMeshes); // pre-allocate space if we know mesh count

    ProcessNode(scene->mRootNode, scene);
}

void ModelData::ProcessNode(const aiNode* node, const aiScene* scene) {
    // process all the node's meshes (if any)
    for (unsigned int i = 0; i < node->mNumMeshes; i++) {
        const aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
        m_meshes.push_back(ProcessMesh(mesh, scene));
    }
    // then do the same for each of its children
    for (unsigned int i = 0; i < node->mNumChildren; i++) {
        ProcessNode(node->mChildren[i], scene);
    }
}

std::unique_ptr<Mesh> ModelData::ProcessMesh(const aiMesh* mesh, const aiScene* scene) {
    std::vector<Vertex> vertices;
    std::vector<GLuint> indices;

    // pre-allocate to avoid reallocations
    vertices.reserve(mesh->mNumVertices);
    indices.reserve(mesh->mNumFaces * 3);

    // process vertices
    for (unsigned int i = 0; i < mesh->mNumVertices; i++) {
        Vertex vertex{};
        vertex.position = glm::vec3(mesh->mVertices[i].x, mesh->mVertices[i].y, mesh->mVertices[i].z);

        // Normal
        if (mesh->HasNormals()) {
            vertex.normal = glm::vec3(mesh->mNormals[i].x, mesh->mNormals[i].y, mesh->mNormals[i].z);
        }

        // UVs
        if (mesh->mTextureCoords[0]) {
            // check if there are any texture coordinates
            vertex.tex_coords = glm::vec2(mesh->mTextureCoords[0][i].x, mesh->mTextureCoords[0][i].y);
        } else {
            vertex.tex_coords = glm::vec2(0.0f, 0.0f);
        }

        vertices.emplace_back(vertex);
    }

    // process indices
    for (unsigned int i = 0; i < mesh->mNumFaces; i++) {
        const aiFace& face = mesh->mFaces[i];
        for (unsigned int j = 0; j < face.mNumIndices; j++) {
            indices.push_back(face.mIndices[j]);
        }
    }

    // process material
    const uint32_t slot_id = mesh->mMaterialIndex;
    if (!m_texture_mapping.contains(slot_id)) {
        // get textures
        const aiMaterial* ai_material = scene->mMaterials[slot_id];
        std::vector<TextureData> textures;
        if (const auto path = GetTexturePath(ai_material, aiTextureType_DIFFUSE); !path.empty()) {
            textures.emplace_back(TextureData{.uniform_name = "material.diffuse", .filepath = path});
        }
        if (const auto path = GetTexturePath(ai_material, aiTextureType_SPECULAR); !path.empty()) {
            textures.emplace_back(TextureData{.uniform_name = "material.specular", .filepath = path});
        }

        m_texture_mapping[slot_id] = textures;
    }

    // Set slot ID on mesh
    auto new_mesh = std::make_unique<Mesh>(std::move(vertices), std::move(indices));
    new_mesh->SetMaterialSlotId(slot_id);

    return new_mesh;
}

std::string ModelData::GetTexturePath(const aiMaterial* ai_material, const aiTextureType type) const {
    const unsigned int texture_count = ai_material->GetTextureCount(type);

    for (unsigned int i = 0; i < texture_count; i++) {
        aiString current_path;
        if (ai_material->GetTexture(type, i, &current_path) != aiReturn_SUCCESS) {
            continue;
        }

        std::string texture_path = current_path.C_Str();

#ifndef NDEBUG
        Log::Add(Log::Level::DEBUG, k_log_model_data, "Texture path: {}", texture_path);
#endif

        if (texture_path.empty())
            continue;

        return m_directory + '/' + texture_path;
    }
    return "";
}

ModelData::ModelData(const std::string& path) {
    LoadModelData(path);
}
