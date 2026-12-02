#include "HDR.hpp"

#include <GL/GLUtil.hpp>

namespace HDR {
    void CreateFramebuffer(uint32_t screenWidth, uint32_t screenHeight) {
        glCreateFramebuffers(1, &Fbo);

        glCreateTextures(GL_TEXTURE_2D, 3, ColorBuffers);
        for (int i = 0; i < 3; ++i) {
            glTextureStorage2D (ColorBuffers[i], 1, GL_RGBA16F, screenWidth, screenHeight);
            glTextureParameteri(ColorBuffers[i], GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            glTextureParameteri(ColorBuffers[i], GL_TEXTURE_MAG_FILTER, GL_LINEAR);

            glNamedFramebufferTexture(Fbo, GL_COLOR_ATTACHMENT0 + i, ColorBuffers[i], 0);
        }

        glCreateTextures(GL_TEXTURE_2D, 1, &DepthBuffer);

        glTextureStorage2D(DepthBuffer, 1, GL_DEPTH_COMPONENT24, screenWidth, screenHeight);
        
        glNamedFramebufferTexture(Fbo, GL_DEPTH_ATTACHMENT, DepthBuffer, 0);

        glNamedFramebufferDrawBuffers(Fbo, 3, (uint32_t[]){ GL_COLOR_ATTACHMENT0, GL_COLOR_ATTACHMENT1, GL_COLOR_ATTACHMENT2 });

        if (glCheckNamedFramebufferStatus(Fbo, GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
            fprintf(stderr, "HDR Framebuffer incomplete\n");
            exit(-1);
        }
    }

    void CreateMSAAFramebuffer(uint32_t screenWidth, uint32_t screenHeight) {
        glCreateFramebuffers(1, &MsaaFbo);

        glCreateTextures(GL_TEXTURE_2D_MULTISAMPLE, 3, MsaaColorBuffers);
        for (int i = 0; i < 3; ++i) {
            glTextureStorage2DMultisample(MsaaColorBuffers[i], MsaaSamples, GL_RGBA16F, screenWidth, screenHeight, GL_TRUE);
            glNamedFramebufferTexture    (MsaaFbo, GL_COLOR_ATTACHMENT0 + i, MsaaColorBuffers[i], 0);
        }

        glCreateTextures(GL_TEXTURE_2D_MULTISAMPLE, 1, &MsaaDepthBuffer);

        glTextureStorage2DMultisample(MsaaDepthBuffer, MsaaSamples, GL_DEPTH_COMPONENT24, screenWidth, screenHeight, GL_TRUE);
        
        glNamedFramebufferTexture(MsaaFbo, GL_DEPTH_ATTACHMENT, MsaaDepthBuffer, 0);

        glNamedFramebufferDrawBuffers(MsaaFbo, 3, (uint32_t[]){ GL_COLOR_ATTACHMENT0, GL_COLOR_ATTACHMENT1, GL_COLOR_ATTACHMENT2 });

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
        GLUtil::DestroyTexture     (ColorBuffers[COLOR_BUFFER_DEFAULT]);
        GLUtil::DestroyTexture     (ColorBuffers[COLOR_BUFFER_BRIGHT]);
        GLUtil::DestroyTexture     (ColorBuffers[COLOR_BUFFER_NORMALS]);
        GLUtil::DestroyTexture     (DepthBuffer);

        GLUtil::DestroyFramebuffer (MsaaFbo);
        GLUtil::DestroyTexture     (MsaaColorBuffers[COLOR_BUFFER_DEFAULT]);
        GLUtil::DestroyTexture     (MsaaColorBuffers[COLOR_BUFFER_BRIGHT]);
        GLUtil::DestroyTexture     (MsaaColorBuffers[COLOR_BUFFER_NORMALS]);
        GLUtil::DestroyTexture     (MsaaDepthBuffer);

        CreateFramebuffer    (screenWidth, screenHeight);
        CreateMSAAFramebuffer(screenWidth, screenHeight);
    }

    void Destroy() {
        GLUtil::DestroyFramebuffer (Fbo);
        GLUtil::DestroyTexture     (ColorBuffers[COLOR_BUFFER_DEFAULT]);
        GLUtil::DestroyTexture     (ColorBuffers[COLOR_BUFFER_BRIGHT]);
        GLUtil::DestroyTexture     (ColorBuffers[COLOR_BUFFER_NORMALS]);
        GLUtil::DestroyTexture     (DepthBuffer);

        GLUtil::DestroyFramebuffer (MsaaFbo);
        GLUtil::DestroyTexture     (MsaaColorBuffers[COLOR_BUFFER_DEFAULT]);
        GLUtil::DestroyTexture     (MsaaColorBuffers[COLOR_BUFFER_BRIGHT]);
        GLUtil::DestroyTexture     (MsaaColorBuffers[COLOR_BUFFER_NORMALS]);
        GLUtil::DestroyTexture     (MsaaDepthBuffer);

        GLUtil::DestroyVertexArray (Vao);
        GLUtil::DestroyVertexBuffer(Vbo);
    }

    void BindFramebuffer(bool msaa) {
        glBindFramebuffer(GL_FRAMEBUFFER, msaa ? MsaaFbo : Fbo);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }

    void ResolveFramebuffer(uint32_t screenWidth, uint32_t screenHeight) {
        for (int i = 0; i < 3; ++i) {
            glNamedFramebufferReadBuffer(MsaaFbo, GL_COLOR_ATTACHMENT0 + i);
            glNamedFramebufferDrawBuffer(Fbo, GL_COLOR_ATTACHMENT0 + i);

            // Ofc assuming screen size = framebuffer size
            glBlitNamedFramebuffer(MsaaFbo, Fbo, 0, 0, screenWidth, screenHeight, 0, 0, screenWidth, screenHeight, GL_COLOR_BUFFER_BIT, GL_NEAREST);
        }
        glNamedFramebufferDrawBuffers(Fbo, 3, (uint32_t[]){ GL_COLOR_ATTACHMENT0, GL_COLOR_ATTACHMENT1, GL_COLOR_ATTACHMENT2 });

        glBlitNamedFramebuffer(MsaaFbo, Fbo, 0, 0, screenWidth, screenHeight, 0, 0, screenWidth, screenHeight, GL_DEPTH_BUFFER_BIT, GL_NEAREST);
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
