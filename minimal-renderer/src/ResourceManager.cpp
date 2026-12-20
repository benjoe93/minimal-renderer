#include <cassert>
#include "ResourceManager.h"

#include <ranges>

#include "Framebuffer.h"
#include "Texture2D.h"
#include "TextureCubemap.h"
#include "Shader.h"
#include "Material.h"
#include "RenderTarget.h"
#include "RenderBuffer.h"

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

    for (const auto& shader: m_shaders | std::views::values) {
        if (shader->NeedsReload()) {
            shader->Reload();
        }
    }
}

Texture2D* ResourceManager::GetTexture2D(const std::string& file_path, bool is_flipped) {
    auto it = m_textures_2d.find(file_path);
    if (it != m_textures_2d.end())
        return it->second.get();

    auto new_texture = std::make_unique<Texture2D>(file_path, is_flipped);
    Texture2D* ptr = new_texture.get();
    m_textures_2d[file_path] = std::move(new_texture);
    return ptr;
}

TextureCubemap* ResourceManager::GetCubemap(const std::unordered_map<CubeSide, std::string>& side_source) {
    // Create consistent key
    std::string key;
    for (const auto &path: side_source | std::views::values) {
        key += path + "|";
    }

    auto it = m_cubemaps.find(key);
    if (it != m_cubemaps.end())
        return it->second.get();

    auto new_cubemap = std::make_unique<TextureCubemap>(side_source);
    TextureCubemap* ptr = new_cubemap.get();
    m_cubemaps[key] = std::move(new_cubemap);
    return ptr;
}

Shader * ResourceManager::GetShader(const std::string &vertex_path, const std::string &fragment_path, const std::string &geometry_path) {
    std::string key = vertex_path + "|" + fragment_path;
    if (!geometry_path.empty()) {
        key = key + "|" + geometry_path;
    }

    auto it = m_shaders.find(key);
    if (it != m_shaders.end())
        return it->second.get();

    auto new_shader = std::make_unique<Shader>(vertex_path, fragment_path, geometry_path);
    Shader* ptr = new_shader.get();
    m_shaders[key] = std::move(new_shader);
    return ptr;
}

Material * ResourceManager::CreateMaterial(const std::string &name, const std::string &vertex_path, const std::string &fragment_path, const std::string &geometry_path) {
    // Note: Material constructor gets shader from ResourceManager
    std::unique_ptr<Material> new_material;
    if (geometry_path.empty()) {
        m_materials[name] = std::make_unique<Material>(vertex_path, fragment_path);
    }
    else {
        m_materials[name] = std::make_unique<Material>(vertex_path, fragment_path, geometry_path);
    }

    return m_materials[name].get();
}

Material * ResourceManager::GetMaterial(const std::string &name) {
    if (m_materials.contains(name)) {
        return m_materials[name].get();
    }

    return nullptr;
}

bool ResourceManager::IsValidMaterial(const std::string &name) const {
    return m_materials.contains(name);
}

RenderTarget* ResourceManager::GetRenderTarget(const std::string& name, GLuint width, GLuint height, GLuint nr_channels) {
    auto it = m_render_targets.find(name);
    if (it != m_render_targets.end())
        return it->second.get();

    auto new_target = std::make_unique<RenderTarget>(width, height, nr_channels);
    RenderTarget* ptr = new_target.get();
    m_render_targets[name] = std::move(new_target);
    return ptr;
}

RenderBuffer* ResourceManager::GetRenderBuffer(const std::string& name, GLuint width, GLuint height) {
    auto it = m_render_buffers.find(name);
    if (it != m_render_buffers.end())
        return it->second.get();

    auto new_buffer = std::make_unique<RenderBuffer>(width, height);
    RenderBuffer* ptr = new_buffer.get();
    m_render_buffers[name] = std::move(new_buffer);
    return ptr;
}

Framebuffer * ResourceManager::GetFramebuffer(const std::string &name) {
    auto it = m_framebuffers.find(name);
    if (it != m_framebuffers.end()) {
        return it->second.get();
    }

    auto new_buffer = std::make_unique<Framebuffer>();
    Framebuffer* ptr = new_buffer.get();
    m_framebuffers[name] = std::move(new_buffer);
    return ptr;
}

void ResourceManager::RemoveTexture2D(const std::string& file_path) {
    m_textures_2d.erase(file_path);
}

void ResourceManager::RemoveShader(const std::string& vertex_path, const std::string& fragment_path, const std::string& geometry_path) {
    std::string key = vertex_path + "|" + fragment_path;
    if (!geometry_path.empty()) {
        key = key + "|" + geometry_path;
    }
    m_shaders.erase(key);
}