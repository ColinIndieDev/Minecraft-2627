#pragma once

#include <cstdint>

#include <glad/glad.h>

#include <Effects/DownSample.hpp>

namespace Godrays {
    inline uint32_t OcclusionFbo = 0, OcclusionColorBuffer = 0, OcclusionRboDepth = 0;

    inline DownSampleBuffer DownSample;

    void CreateFramebuffer(uint32_t screenWidth, uint32_t screenHeight);

    void Init   (uint32_t screenWidth, uint32_t screenHeight);
    void Resize (uint32_t screenWidth, uint32_t screenHeight);
    void Destroy();

    void BindOcclusionFramebuffer();
    void UnbindOcclusionFramebuffer();

    void SampleDown(const Shader &downSampleShader, uint32_t screenWidth, uint32_t screenHeight);
}
