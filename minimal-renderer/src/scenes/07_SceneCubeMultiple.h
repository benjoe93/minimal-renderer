#pragma once
#include <memory>
#include "../Scene.h"

class Renderer;
class IndexBuffer;
class Texture2D;
class Shader;
class VertexArray;
class VertexBuffer;
class Material;

class SceneCubeMultiple : public Scene
{
private:
    std::unique_ptr<VertexArray> va;
    std::unique_ptr<VertexBuffer> vb;
    std::unique_ptr<IndexBuffer> ib;

    std::shared_ptr<Material> material;

public:
    SceneCubeMultiple();

    static std::string StaticName() { return "07_MultipleCubes"; }

    void OnRender() override;
};
