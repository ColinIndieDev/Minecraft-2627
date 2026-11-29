#pragma once

#include <cstdint>

#include <glad/glad.h>

namespace HDR {
    inline uint32_t Fbo = 0, RboDepth = 0; 
    inline uint32_t ColorBuffers[2] = {0};
    inline uint32_t MsaaFbo = 0, MsaaRboDepth = 0; 
    inline uint32_t MsaaColorBuffers[2] = {0};
    inline uint32_t MsaaSamples = 4;
    inline uint32_t Vao = 0, Vbo = 0;

    void CreateFramebuffer(uint32_t screenWidth, uint32_t screenHeight);
    void CreateMSAAFramebuffer(uint32_t screenWidth, uint32_t screenHeight);

    void Init(uint32_t screenWidth, uint32_t screenHeight);
    void Resize(uint32_t screenWidth, uint32_t screenHeight);
    void Destroy();

    void BindFramebuffer(bool msaa);
    void ResolveFramebuffer(uint32_t screenWidth, uint32_t screenHeight);
    void UnbindFramebuffer();

    void DrawScreenQuad();
}
