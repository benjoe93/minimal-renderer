#include "ResourceManager.h"
#include <cassert>
#include <map>

#include <ranges>

#include "Framebuffer.h"
#include "ModelData.h"
#include "Shader.h"
#include "Texture2D.h"
#include "TextureCubemap.h"

constexpr Log::Group k_log_resource_manager{"ResourceManager"};

static ResourceManager* s_instance = nullptr;

void ResourceManager::Init() {
    assert(!s_instance && "ResourceManager already initialized!");
    s_instance = new ResourceManager();
}

void ResourceManager::Shutdown() {
    assert(s_instance && "ResourceManager not initialized!");
    delete s_instance;
    s_instance = nullptr;
}

ResourceManager& ResourceManager::Get() {
    assert(s_instance && "ResourceManager not initialized! Call Init() first.");
    return *s_instance;
}

void ResourceManager::ReloadChangedShaders(double delta_time) {
    m_reload_time += delta_time;
    if (m_reload_time < 1.0) return;
    m_reload_time = 0.0;

    for (const auto& shader : m_shaders | std::views::values) {
        if (shader->NeedsReload()) {
            shader->Reload();
        }
    }
}

Texture2D* ResourceManager::GetTexture2D(const std::string& file_path, bool is_flipped) {
    if (const auto it = m_textures_2d.find(file_path); it != m_textures_2d.end())
        return it->second.get();

    auto [new_it, inserted] = m_textures_2d.emplace(file_path, std::make_unique<Texture2D>(file_path, is_flipped));
    return new_it->second.get();
}

TextureCubemap* ResourceManager::GetCubemap(const std::unordered_map<CubeSide, std::string>& side_source) {
    // Key on side + path, sorted by side so equal inputs always give the same key
    std::string key;
    for (const auto& [side, path] : std::map(side_source.begin(), side_source.end())) {
        key += std::to_string(static_cast<int>(side)) + ":" + path + "|";
    }

    if (const auto it = m_cubemaps.find(key); it != m_cubemaps.end())
        return it->second.get();

    auto [new_it, inserted] = m_cubemaps.emplace(key, std::make_unique<TextureCubemap>(side_source));
    return new_it->second.get();
}

Shader* ResourceManager::GetShader(const std::string& vertex_path, const std::string& fragment_path,
                                   const std::string& geometry_path) {
    std::string key = vertex_path + "|" + fragment_path;
    if (!geometry_path.empty()) {
        key = key + "|" + geometry_path;
    }

    if (const auto it = m_shaders.find(key); it != m_shaders.end())
        return it->second.get();

    auto [new_it, inserted] = m_shaders.emplace(key, std::make_unique<Shader>(vertex_path, fragment_path, geometry_path));
    return new_it->second.get();
}

void ResourceManager::RemoveTexture2D(const std::string& file_path) {
    m_textures_2d.erase(file_path);
}

void ResourceManager::RemoveShader(const std::string& vertex_path, const std::string& fragment_path,
                                   const std::string& geometry_path) {
    std::string key = vertex_path + "|" + fragment_path;
    if (!geometry_path.empty()) {
        key = key + "|" + geometry_path;
    }
    m_shaders.erase(key);
}

ModelData* ResourceManager::GetModelData(const std::string& file_path) {
    if (const auto it = m_model_data.find(file_path); it != m_model_data.end()) {
        return it->second.get();
    }

    auto [new_it, inserted] = m_model_data.emplace(file_path, std::make_unique<ModelData>(file_path));
    return new_it->second.get();
}
