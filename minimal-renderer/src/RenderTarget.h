#pragma once
#include <glad/glad.h>
#include "Texture.h"

/**
 * Empty color texture that a framebuffer renders into and shaders can sample afterwards.
 */
class RenderTarget : public Texture
{
public:
    RenderTarget(GLuint width, GLuint height, GLuint nr_channels);
    void Resize(GLuint width, GLuint height);

};