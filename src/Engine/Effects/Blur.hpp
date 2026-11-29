#pragma once

#include <cstdint>

#include <glad/glad.h>

#include <Core/Shader.hpp>

struct BlurBuffer {
    uint32_t pingPongFbo[2] = {0};
    uint32_t pingPongColorBuffers[2] = {0};
    uint32_t vao = 0, vbo = 0;
    int finalBlurHorizontal = -1;

    BlurBuffer  () = default;
    BlurBuffer  (uint32_t screenWidth, uint32_t screenHeight);
    void Resize (uint32_t screenWidth, uint32_t screenHeight);
    void Destroy();

    void BlurColorBuffer  (const Shader &shader, uint32_t colorBuffer, int totalBlurAmount);
    uint32_t GetBlurBuffer();
};
