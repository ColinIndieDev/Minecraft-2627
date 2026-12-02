#pragma once

#include <cstdint>

#include <glad/glad.h>

namespace HDR {
    enum ColorBufferType {
        COLOR_BUFFER_DEFAULT = 0,
        COLOR_BUFFER_BRIGHT,
        COLOR_BUFFER_NORMALS
    };

    inline uint32_t Fbo = 0, DepthBuffer = 0; 
    inline uint32_t ColorBuffers[3] = {0};
    inline uint32_t MsaaFbo = 0, MsaaDepthBuffer = 0; 
    inline uint32_t MsaaColorBuffers[3] = {0};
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
