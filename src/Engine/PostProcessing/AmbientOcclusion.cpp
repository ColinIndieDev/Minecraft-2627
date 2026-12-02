#include "AmbientOcclusion.hpp"
#include "GL/GLUtil.hpp"

namespace AO {
    void CreateFramebuffers(uint32_t screenWidth, uint32_t screenHeight) {
        glCreateFramebuffers(1, &SsaoFbo);

        glCreateTextures   (GL_TEXTURE_2D, 1, &SsaoColorBuffer);
        glTextureStorage2D (SsaoColorBuffer, 1, GL_R32F, screenWidth, screenHeight);
        glTextureParameteri(SsaoColorBuffer, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTextureParameteri(SsaoColorBuffer, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

        glNamedFramebufferTexture(SsaoFbo, GL_COLOR_ATTACHMENT0, SsaoColorBuffer, 0);

        if (glCheckNamedFramebufferStatus(SsaoFbo, GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
            fprintf(stderr, "SSAO Framebuffer incomplete\n");
            exit(-1);
        }

        glCreateFramebuffers(1, &PrepassFbo);

        glCreateTextures   (GL_TEXTURE_2D, 1, &PrepassNormalBuffer);
        glTextureStorage2D (PrepassNormalBuffer, 1, GL_RGBA16F, screenWidth, screenHeight);
        glTextureParameteri(PrepassNormalBuffer, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTextureParameteri(PrepassNormalBuffer, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        glNamedFramebufferTexture(PrepassFbo, GL_COLOR_ATTACHMENT0, PrepassNormalBuffer, 0);

        glCreateTextures   (GL_TEXTURE_2D, 1, &PrepassDepthBuffer);
        glTextureStorage2D (PrepassDepthBuffer, 1, GL_DEPTH_COMPONENT24, screenWidth, screenHeight);

        glNamedFramebufferTexture(PrepassFbo, GL_DEPTH_ATTACHMENT, PrepassDepthBuffer, 0);

        if (glCheckNamedFramebufferStatus(PrepassFbo, GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
            fprintf(stderr, "SSAO Depth Prepass Framebuffer incomplete\n");
            exit(-1);
        }
    }

    void CreateKernelNoise() {
        std::uniform_real_distribution<float> randFloat(0.0f, 1.0f);
        std::default_random_engine gen;

        for (int i = 0; i < 64; ++i) {
            glm::vec3 sample(randFloat(gen) * 2.0f - 1.0f, randFloat(gen) * 2.0f - 1.0f, randFloat(gen));
            sample = glm::normalize(sample);
            sample *= randFloat(gen);
            float scale = (float)i / 64.0f;

            scale = 0.1f + scale * scale * (1.0f - 0.1f); 
            sample *= scale;
            SsaoKernel[i] = sample;
        }

        for (int i = 0; i < 16; ++i) {
            glm::vec3 noise(randFloat(gen) * 2.0f - 1.0f, randFloat(gen) * 2.0f - 1.0f, 0.0f);
            SsaoNoise[i] = noise;
        }

        glCreateTextures(GL_TEXTURE_2D, 1, &SsaoNoiseTexture);

        glTextureStorage2D (SsaoNoiseTexture, 1, GL_RGBA32F, 4, 4);
        glTextureSubImage2D(SsaoNoiseTexture, 0, 0, 0, 4, 4, GL_RGB, GL_FLOAT, SsaoNoise);

        glTextureParameteri(SsaoNoiseTexture, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTextureParameteri(SsaoNoiseTexture, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTextureParameteri(SsaoNoiseTexture, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTextureParameteri(SsaoNoiseTexture, GL_TEXTURE_WRAP_T, GL_REPEAT);
    }

    void Init(uint32_t screenWidth, uint32_t screenHeight) {
        CreateFramebuffers(screenWidth, screenHeight);
        CreateKernelNoise();
        blur = BlurBuffer(screenWidth, screenHeight);

        float vertices[] = {
            -1.0f,  1.0f, 0.0f, 0.0f, 1.0f,
            -1.0f, -1.0f, 0.0f, 0.0f, 0.0f,
             1.0f,  1.0f, 0.0f, 1.0f, 1.0f,
             1.0f, -1.0f, 0.0f, 1.0f, 0.0f,
        };

        glCreateVertexArrays(1, &Vao);
        glCreateBuffers     (1, &Vbo);

        glNamedBufferData        (Vbo, sizeof(vertices), vertices, GL_STATIC_DRAW);
        glVertexArrayVertexBuffer(Vao, 0, Vbo, 0, 5 * sizeof(float));

        glVertexArrayAttribFormat (Vao, 0, 3, GL_FLOAT, GL_FALSE, 0);
        glEnableVertexArrayAttrib (Vao, 0);
        glVertexArrayAttribFormat (Vao, 1, 2, GL_FLOAT, GL_FALSE, 3 * sizeof(float));
        glEnableVertexArrayAttrib (Vao, 1);
        glVertexArrayAttribBinding(Vao, 0, 0);
        glVertexArrayAttribBinding(Vao, 1, 0);
    }

    void Resize(uint32_t screenWidth, uint32_t screenHeight) {
        GLUtil::DestroyFramebuffer(SsaoFbo);
        GLUtil::DestroyTexture    (SsaoColorBuffer);

        GLUtil::DestroyFramebuffer(PrepassFbo);
        GLUtil::DestroyTexture    (PrepassNormalBuffer);
        GLUtil::DestroyTexture    (PrepassDepthBuffer);

        CreateFramebuffers(screenWidth, screenHeight);
        blur.Resize(screenWidth, screenHeight);
    }

    void Destroy() {
        GLUtil::DestroyFramebuffer(SsaoFbo);
        GLUtil::DestroyTexture    (SsaoColorBuffer);

        GLUtil::DestroyFramebuffer(PrepassFbo);
        GLUtil::DestroyTexture    (PrepassNormalBuffer);
        GLUtil::DestroyTexture    (PrepassDepthBuffer);

        GLUtil::DestroyTexture(SsaoNoiseTexture);

        GLUtil::DestroyVertexArray (Vao);
        GLUtil::DestroyVertexBuffer(Vbo);

        blur.Destroy();
    }

    void GenTexture(const Shader &shader, const Shader &blurShader, const glm::mat4 &projection, uint32_t depthBuffer, uint32_t normalBuffer) {
        glBindFramebuffer(GL_FRAMEBUFFER, SsaoFbo);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glDisable(GL_BLEND);
    
        shader.Use();
        for (int i = 0; i < 64; ++i) {
            shader.SetVector3("samples[" + std::to_string(i) + "]", SsaoKernel[i]);
        }
        shader.SetMatrix4("projection", projection);
        shader.SetVector2("noiseScale", glm::vec2(Window::ScreenWidth * 0.25f, Window::ScreenHeight * 0.25f));

        glBindTextureUnit(0, depthBuffer);
        glBindTextureUnit(1, normalBuffer);
        glBindTextureUnit(2, SsaoNoiseTexture);

        glBindVertexArray(Vao);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

        glBindVertexArray(0);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glEnable(GL_BLEND);

        blur.BlurColorBuffer(blurShader, SsaoColorBuffer, 2);
    }

    void BindPrepassFramebuffer() {
        glBindFramebuffer(GL_FRAMEBUFFER, PrepassFbo);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }

    void UnbindPrepassFramebuffer() {
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }
}
