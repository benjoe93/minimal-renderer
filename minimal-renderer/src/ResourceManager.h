#pragma once
#include <unordered_map>
#include <memory>
#include <string>
#include <glad/glad.h>


class Texture2D;
class TextureCubemap;
class Shader;
class Material;
class ModelData;
enum class CubeSide;

/**
 * Singleton that owns and caches textures, cubemaps and shaders, and hot-reloads changed shaders.
 * Returned pointers are non-owning.
 */
class ResourceManager
{
private:
    ResourceManager() = default;
    ~ResourceManager() = default;

    ResourceManager(const ResourceManager&) = delete;
    ResourceManager& operator=(const ResourceManager&) = delete;

    double m_reload_time;

    // Separate maps for different resource types
    std::unordered_map<std::string, std::unique_ptr<Texture2D>> m_textures_2d;
    std::unordered_map<std::string, std::unique_ptr<TextureCubemap>> m_cubemaps;
    std::unordered_map<std::string, std::unique_ptr<Shader>> m_shaders;
    std::unordered_map<std::string, std::unique_ptr<ModelData>> m_model_data;

public:
    static void Init();
    static void Shutdown();
    static ResourceManager& Get();

    void ReloadChangedShaders(double delta_time);
    
    // Returns non-owning pointers - ResourceManager retains ownership
    Texture2D* GetTexture2D(const std::string& file_path, bool is_flipped = true);
    TextureCubemap* GetCubemap(const std::unordered_map<CubeSide, std::string>& side_source);
    Shader* GetShader(const std::string& vertex_path, const std::string& fragment_path, const std::string& geometry_path = {});

    // Manual resource removal
    void RemoveTexture2D(const std::string& file_path);
    void RemoveShader(const std::string& vertex_path, const std::string& fragment_path, const std::string& geometry_path = {});

    // Resource statistics
    size_t GetTextureCount() const { return m_textures_2d.size() + m_cubemaps.size(); }
    size_t GetShaderCount() const { return m_shaders.size(); }

    ModelData* GetModelData(const std::string& file_path);
};