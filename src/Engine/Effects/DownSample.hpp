#pragma once

#include <cstdint>

#include <Core/Shader.hpp>

struct DownSampleBuffer {
    uint32_t fbo = 0, colorBuffer = 0;
    uint32_t width = 0, height = 0; 
    uint32_t vao = 0, vbo = 0;

    DownSampleBuffer() = default;
    void Destroy();

    void DownSampleSrc(const Shader &shader, uint32_t src, uint32_t srcWidth, uint32_t srcHeight, uint32_t divisor);

    uint32_t GetBuffer();
};
