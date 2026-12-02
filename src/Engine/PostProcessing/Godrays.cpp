#include "Godrays.hpp"

#include <GL/GLUtil.hpp>
#include <Core/Shader.hpp>

namespace Godrays {
    void CreateFramebuffer(uint32_t screenWidth, uint32_t screenHeight) {
        glCreateFramebuffers(1, &OcclusionFbo);

        glCreateTextures  (GL_TEXTURE_2D, 1, &OcclusionColorBuffer);
        glTextureStorage2D(OcclusionColorBuffer, 1, GL_RGBA8, screenWidth, screenHeight);

        glTextureParameteri(OcclusionColorBuffer, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTextureParameteri(OcclusionColorBuffer, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        glCreateRenderbuffers     (1, &OcclusionRboDepth);
        glNamedRenderbufferStorage(OcclusionRboDepth, GL_DEPTH_COMPONENT24, screenWidth, screenHeight);

        glNamedFramebufferRenderbuffer(OcclusionFbo, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, OcclusionRboDepth);

        glNamedFramebufferTexture(OcclusionFbo, GL_COLOR_ATTACHMENT0, OcclusionColorBuffer, 0);

        if (glCheckNamedFramebufferStatus(OcclusionFbo, GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
            fprintf(stderr, "Occlusion Framebuffer incomplete\n");
            exit(-1);
        }
    }

    void Init(uint32_t screenWidth, uint32_t screenHeight) {
        CreateFramebuffer(screenWidth, screenHeight); 
    }

    void Resize(uint32_t screenWidth, uint32_t screenHeight) {
        GLUtil::DestroyFramebuffer (OcclusionFbo);
        GLUtil::DestroyRenderbuffer(OcclusionRboDepth);
        GLUtil::DestroyTexture     (OcclusionColorBuffer);

        CreateFramebuffer(screenWidth, screenHeight); 
    }

    void Destroy() {
        GLUtil::DestroyFramebuffer (OcclusionFbo);
        GLUtil::DestroyRenderbuffer(OcclusionRboDepth);
        GLUtil::DestroyTexture     (OcclusionColorBuffer);

        DownSample.Destroy();
    }

    void BindOcclusionFramebuffer() {
        glBindFramebuffer(GL_FRAMEBUFFER, OcclusionFbo);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }

    void UnbindOcclusionFramebuffer() {
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }

    void SampleDown(const Shader &downSampleShader, uint32_t screenWidth, uint32_t screenHeight) {
        DownSample.DownSampleSrc(downSampleShader, OcclusionColorBuffer, screenWidth, screenHeight, 4);
    }
}
