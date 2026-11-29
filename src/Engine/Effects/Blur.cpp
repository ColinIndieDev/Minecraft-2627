#include "Blur.hpp"

#include <GL/GLUtil.hpp>

void CreateFramebuffers(uint32_t pingPongFbo[2], uint32_t pingPongColorBuffers[2], uint32_t screenWidth, uint32_t screenHeight) {
    glCreateFramebuffers(2, pingPongFbo);
    glCreateTextures(GL_TEXTURE_2D, 2, pingPongColorBuffers);
    for (int i = 0; i < 2; ++i) {
        glTextureStorage2D (pingPongColorBuffers[i], 1, GL_RGBA16F, screenWidth, screenHeight);
        glTextureParameteri(pingPongColorBuffers[i], GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTextureParameteri(pingPongColorBuffers[i], GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTextureParameteri(pingPongColorBuffers[i], GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTextureParameteri(pingPongColorBuffers[i], GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

        glNamedFramebufferTexture(pingPongFbo[i], GL_COLOR_ATTACHMENT0, pingPongColorBuffers[i], 0);

        if (glCheckNamedFramebufferStatus(pingPongFbo[i], GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
            fprintf(stderr, "Ping Pong Framebuffer incomplete\n");
            exit(-1);
        }
    }
}

BlurBuffer::BlurBuffer(uint32_t screenWidth, uint32_t screenHeight) {
    CreateFramebuffers(pingPongFbo, pingPongColorBuffers, screenWidth, screenHeight);

    float vertices[] = {
        -1.0f,  1.0f, 0.0f, 0.0f, 1.0f,
        -1.0f, -1.0f, 0.0f, 0.0f, 0.0f,
         1.0f,  1.0f, 0.0f, 1.0f, 1.0f,
         1.0f, -1.0f, 0.0f, 1.0f, 0.0f,
    };

    glCreateVertexArrays      (1, &vao);
    glCreateBuffers           (1, &vbo);

    glNamedBufferData         (vbo, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexArrayVertexBuffer (vao, 0, vbo, 0, 5 * sizeof(float));

    glVertexArrayAttribFormat (vao, 0, 3, GL_FLOAT, GL_FALSE, 0);
    glEnableVertexArrayAttrib (vao, 0);
    glVertexArrayAttribFormat (vao, 1, 2, GL_FLOAT, GL_FALSE, 3 * sizeof(float));
    glEnableVertexArrayAttrib (vao, 1);
    glVertexArrayAttribBinding(vao, 0, 0);
    glVertexArrayAttribBinding(vao, 1, 0);
}

void BlurBuffer::Resize(uint32_t screenWidth, uint32_t screenHeight) {
    GLUtil::DestroyFramebuffer(pingPongFbo[0]);
    GLUtil::DestroyFramebuffer(pingPongFbo[1]);
    GLUtil::DestroyTexture    (pingPongColorBuffers[0]);
    GLUtil::DestroyTexture    (pingPongColorBuffers[1]);

    CreateFramebuffers(pingPongFbo, pingPongColorBuffers, screenWidth, screenHeight);
}

void BlurBuffer::Destroy() {
    GLUtil::DestroyFramebuffer(pingPongFbo[0]);
    GLUtil::DestroyFramebuffer(pingPongFbo[1]);
    GLUtil::DestroyTexture    (pingPongColorBuffers[0]);
    GLUtil::DestroyTexture    (pingPongColorBuffers[1]);

    GLUtil::DestroyVertexArray (vao);
    GLUtil::DestroyVertexBuffer(vbo);
}

void BlurBuffer::BlurColorBuffer(const Shader &shader, uint32_t colorBuffer, int totalBlurAmount) {
    bool horizontal = true;
    bool firstIteration = true;

    shader.Use();
    for (int i = 0; i < totalBlurAmount; ++i) {
        glBindFramebuffer(GL_FRAMEBUFFER, pingPongFbo[horizontal]);

        shader.SetInt("horizontal", horizontal);

        glBindTextureUnit(0, firstIteration ? colorBuffer : pingPongColorBuffers[!horizontal]);
        if (firstIteration) {
            glBindVertexArray(vao);
        }
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

        horizontal = !horizontal;
        if (firstIteration) {
            firstIteration = false;
        }
    }

    glBindVertexArray(0);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    finalBlurHorizontal = horizontal;
}

uint32_t BlurBuffer::GetBlurBuffer() {
    if (finalBlurHorizontal == -1) {
        fprintf(stderr, "Blur buffer was not blured yet\n");
        exit(-1);
    }
    return pingPongColorBuffers[!finalBlurHorizontal];
}
