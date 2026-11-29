#include "DownSample.hpp"

#include <GL/GLUtil.hpp>
#include <Core/Window.hpp>

void CreateFramebuffers(uint32_t &fbo, uint32_t &colorBuffer, uint32_t width, uint32_t height) {
    glCreateFramebuffers(1, &fbo);
    glCreateTextures(GL_TEXTURE_2D, 1, &colorBuffer);
    glTextureStorage2D (colorBuffer, 1, GL_RGBA16F, width, height);
    glTextureParameteri(colorBuffer, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTextureParameteri(colorBuffer, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTextureParameteri(colorBuffer, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTextureParameteri(colorBuffer, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glNamedFramebufferTexture(fbo, GL_COLOR_ATTACHMENT0, colorBuffer, 0);

    if (glCheckNamedFramebufferStatus(fbo, GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        fprintf(stderr, "Downsample Framebuffer incomplete\n");
        exit(-1);
    }
}

void DownSampleBuffer::Destroy() {
    GLUtil::DestroyFramebuffer(fbo);
    GLUtil::DestroyTexture    (colorBuffer);

    GLUtil::DestroyVertexArray (vao);
    GLUtil::DestroyVertexBuffer(vbo);
}

void DownSampleBuffer::DownSampleSrc(const Shader &shader, uint32_t src, uint32_t srcWidth, uint32_t srcHeight, uint32_t divisor) {
    if (vao == 0 || vbo == 0) {
        float vertices[] = {
            -1.0f,  1.0f, 0.0f, 0.0f, 1.0f,
            -1.0f, -1.0f, 0.0f, 0.0f, 0.0f,
             1.0f,  1.0f, 0.0f, 1.0f, 1.0f,
             1.0f, -1.0f, 0.0f, 1.0f, 0.0f,
        };

        glCreateVertexArrays(1, &vao);
        glCreateBuffers     (1, &vbo);

        glNamedBufferData         (vbo, sizeof(vertices), vertices, GL_STATIC_DRAW);
        glVertexArrayVertexBuffer (vao, 0, vbo, 0, 5 * sizeof(float));

        glVertexArrayAttribFormat (vao, 0, 3, GL_FLOAT, GL_FALSE, 0);
        glEnableVertexArrayAttrib (vao, 0);
        glVertexArrayAttribFormat (vao, 1, 2, GL_FLOAT, GL_FALSE, 3 * sizeof(float));
        glEnableVertexArrayAttrib (vao, 1);
        glVertexArrayAttribBinding(vao, 0, 0);
        glVertexArrayAttribBinding(vao, 1, 0);
    }

    if (fbo == 0 || colorBuffer == 0 || width != srcWidth / divisor || height != srcHeight / divisor) {
        GLUtil::DestroyFramebuffer(fbo);
        GLUtil::DestroyTexture    (colorBuffer);

        width = srcWidth   / divisor;
        height = srcHeight / divisor;

        CreateFramebuffers(fbo, colorBuffer, width, height); 
    }

    shader.Use();
    shader.SetInt("src", 0);
    shader.SetVector2("srcResolution", glm::vec2(srcWidth, srcHeight));
    shader.SetInt("blockSize", divisor);
    
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    glViewport(0, 0, width, height);
    glBindTextureUnit(0, src);
    glBindVertexArray(vao);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    glBindVertexArray(0);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glViewport(0, 0, Window::ScreenWidth, Window::ScreenHeight);
}

uint32_t DownSampleBuffer::GetBuffer() {
    return colorBuffer;
}
