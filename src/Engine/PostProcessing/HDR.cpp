#include "HDR.hpp"

#include <GL/GLUtil.hpp>

namespace HDR {
    void CreateFramebuffer(uint32_t screenWidth, uint32_t screenHeight) {
        glCreateFramebuffers(1, &Fbo);

        glCreateTextures(GL_TEXTURE_2D, 2, ColorBuffers);
        for (int i = 0; i < 2; ++i) {
            glTextureStorage2D (ColorBuffers[i], 1, GL_RGBA16F, screenWidth, screenHeight);
            glTextureParameteri(ColorBuffers[i], GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            glTextureParameteri(ColorBuffers[i], GL_TEXTURE_MAG_FILTER, GL_LINEAR);

            glNamedFramebufferTexture(Fbo, GL_COLOR_ATTACHMENT0 + i, ColorBuffers[i], 0);
        }

        glCreateRenderbuffers     (1, &RboDepth);
        glNamedRenderbufferStorage(RboDepth, GL_DEPTH_COMPONENT24, screenWidth, screenHeight);

        glNamedFramebufferRenderbuffer(Fbo, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, RboDepth);

        glBindFramebuffer(GL_FRAMEBUFFER, Fbo);
        glDrawBuffers    (2, (uint32_t[]){ GL_COLOR_ATTACHMENT0, GL_COLOR_ATTACHMENT1 });
        glBindFramebuffer(GL_FRAMEBUFFER, 0);

        if (glCheckNamedFramebufferStatus(Fbo, GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
            fprintf(stderr, "HDR Framebuffer incomplete\n");
            exit(-1);
        }
    }

    void CreateMSAAFramebuffer(uint32_t screenWidth, uint32_t screenHeight) {
        glCreateFramebuffers(1, &MsaaFbo);

        glCreateTextures(GL_TEXTURE_2D_MULTISAMPLE, 2, MsaaColorBuffers);
        for (int i = 0; i < 2; ++i) {
            glTextureStorage2DMultisample(MsaaColorBuffers[i], MsaaSamples, GL_RGBA16F, screenWidth, screenHeight, GL_TRUE);

            glNamedFramebufferTexture(MsaaFbo, GL_COLOR_ATTACHMENT0 + i, MsaaColorBuffers[i], 0);
        }

        glCreateRenderbuffers                (1, &MsaaRboDepth);
        glNamedRenderbufferStorageMultisample(MsaaRboDepth, MsaaSamples, GL_DEPTH_COMPONENT24, screenWidth, screenHeight);

        glNamedFramebufferRenderbuffer(MsaaFbo, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, MsaaRboDepth);

        glBindFramebuffer(GL_FRAMEBUFFER, MsaaFbo);
        glDrawBuffers    (2, (uint32_t[]){ GL_COLOR_ATTACHMENT0, GL_COLOR_ATTACHMENT1 });
        glBindFramebuffer(GL_FRAMEBUFFER, 0);

        if (glCheckNamedFramebufferStatus(MsaaFbo, GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
            fprintf(stderr, "MSAA HDR Framebuffer incomplete\n");
            exit(-1);
        }
    }

    void Init(uint32_t screenWidth, uint32_t screenHeight) {
        CreateFramebuffer    (screenWidth, screenHeight);
        CreateMSAAFramebuffer(screenWidth, screenHeight);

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
        GLUtil::DestroyFramebuffer (Fbo);
        GLUtil::DestroyTexture     (ColorBuffers[0]);
        GLUtil::DestroyTexture     (ColorBuffers[1]);
        GLUtil::DestroyRenderbuffer(RboDepth);

        GLUtil::DestroyFramebuffer (MsaaFbo);
        GLUtil::DestroyTexture     (MsaaColorBuffers[0]);
        GLUtil::DestroyTexture     (MsaaColorBuffers[1]);
        GLUtil::DestroyRenderbuffer(MsaaRboDepth);

        CreateFramebuffer    (screenWidth, screenHeight);
        CreateMSAAFramebuffer(screenWidth, screenHeight);
    }

    void Destroy() {
        GLUtil::DestroyFramebuffer (Fbo);
        GLUtil::DestroyTexture     (ColorBuffers[0]);
        GLUtil::DestroyTexture     (ColorBuffers[1]);
        GLUtil::DestroyRenderbuffer(RboDepth);

        GLUtil::DestroyFramebuffer (MsaaFbo);
        GLUtil::DestroyTexture     (MsaaColorBuffers[0]);
        GLUtil::DestroyTexture     (MsaaColorBuffers[1]);
        GLUtil::DestroyRenderbuffer(MsaaRboDepth);

        GLUtil::DestroyVertexArray (Vao);
        GLUtil::DestroyVertexBuffer(Vbo);
    }

    void BindFramebuffer(bool msaa) {
        glBindFramebuffer(GL_FRAMEBUFFER, msaa ? MsaaFbo : Fbo);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }

    void ResolveFramebuffer(uint32_t screenWidth, uint32_t screenHeight) {
        // Ofc assuming screen size = framebuffer size
        glBlitNamedFramebuffer(MsaaFbo, Fbo, 0, 0, screenWidth, screenHeight, 0, 0, screenWidth, screenHeight, GL_COLOR_BUFFER_BIT, GL_NEAREST);
    }

    void UnbindFramebuffer() {
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }

    void DrawScreenQuad() {
        glBindVertexArray(Vao);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
        glBindVertexArray(0);
    }
}
