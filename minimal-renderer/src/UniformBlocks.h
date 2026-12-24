// Created by benjoe on 23/12/2026.

#pragma once
#include <array>
#include <glad/glad.h>


/**
 * Name of a shader uniform block and the fixed binding point reserved for it.
 */
struct UniformBlock {
    const char* name;
    GLuint binding_point;
};

// Named entry for Renderer
inline constexpr UniformBlock k_frame_data_block{.name = "FrameData", .binding_point = 0};

// Full list for Shader to loop over
inline constexpr std::array k_uniform_blocks{
    k_frame_data_block,
};

