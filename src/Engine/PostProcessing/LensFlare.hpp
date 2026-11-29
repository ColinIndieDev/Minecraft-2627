#pragma once

#include <cstdint>

#include <Effects/Blur.hpp>
#include <Effects/DownSample.hpp>

namespace LensFlare {
    inline uint32_t Fbo = 0, ColorBuffer = 0;
    inline uint32_t Vao = 0, Vbo = 0;
    inline uint32_t LensColorTexture = 0, LensDirtTexture = 0, StarburstTexture = 0;

    inline DownSampleBuffer DownSample;
    inline BlurBuffer Blur;

    void CreateFramebuffer(uint32_t screenWidth, uint32_t screenHeight);

    void Init   (uint32_t screenWidth, uint32_t screenHeight, const std::string &lensColorPath, const std::string &lensDirtPath, const std::string &starburstPath);
    void Resize (uint32_t screenWidth, uint32_t screenHeight);
    void Destroy();

    void ApplyLensFlare(const Shader &blurShader, const Shader &downSampleShader, const Shader &shader, uint32_t colorBuffer, uint32_t width, uint32_t height);
}
