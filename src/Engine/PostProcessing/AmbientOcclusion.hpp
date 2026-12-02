#pragma once

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <random>

#include <glad/glad.h>
#include <glm/glm.hpp>

#include <GL/GLUtil.hpp>
#include <Core/Window.hpp>
#include <Core/Shader.hpp>
#include <Effects/Blur.hpp>

namespace AO {
    inline uint32_t SsaoFbo = 0;
    inline uint32_t SsaoColorBuffer = 0;
    inline uint32_t PrepassFbo = 0;
    inline uint32_t PrepassDepthBuffer = 0;
    inline uint32_t PrepassNormalBuffer = 0;

    inline glm::vec3 SsaoKernel[64];
    inline glm::vec3 SsaoNoise[16];
    inline uint32_t SsaoNoiseTexture = 0;

    inline BlurBuffer blur;

    inline uint32_t Vao = 0, Vbo = 0;

    void CreateFramebuffers(uint32_t screenWidth, uint32_t screenHeight);
    void CreateKernelNoise ();

    void Init   (uint32_t screenWidth, uint32_t screenHeight);
    void Resize (uint32_t screenWidth, uint32_t screenHeight);
    void Destroy();

    void GenTexture(const Shader &shader, const Shader &blurShader, const glm::mat4 &projection, uint32_t depthBuffer, uint32_t normalBuffer);

    void BindPrepassFramebuffer  ();
    void UnbindPrepassFramebuffer();
}
