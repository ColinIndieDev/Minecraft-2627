#include "LensFlare.hpp"
#include "Effects/Blur.hpp"

#include <Core/Window.hpp>
#include <GL/GLUtil.hpp>

void LoadLensTexture1D(uint32_t &texture, const std::string &path) {
    glCreateTextures(GL_TEXTURE_1D, 1, &texture);
    glTextureParameteri(texture, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTextureParameteri(texture, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTextureParameteri(texture, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTextureParameteri(texture, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    int w = 0, h = 0, c = 0;
    uint8_t *pixels = stbi_load(path.c_str(), &w, &h, &c, 4);
    if (pixels) {
        glTextureStorage1D(texture, 1, GL_RGBA8, w);
        glTextureSubImage1D(texture, 0, 0, w, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
    } else {
        fprintf(stderr, "Failed to load texture at path: %s\n", path.c_str());
        exit(-1);
    }
    stbi_image_free(pixels);
}

void LoadLensTexture2D(uint32_t &texture, const std::string &path) {
    glCreateTextures(GL_TEXTURE_2D, 1, &texture);
    glTextureParameteri(texture, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTextureParameteri(texture, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTextureParameteri(texture, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTextureParameteri(texture, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    int w = 0, h = 0, c = 0;
    uint8_t *pixels = stbi_load(path.c_str(), &w, &h, &c, 4);
    if (pixels) {
        glTextureStorage2D(texture, 1, GL_RGBA8, w, h);
        glTextureSubImage2D(texture, 0, 0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
    } else {
        fprintf(stderr, "Failed to load texture at path: %s\n", path.c_str());
        exit(-1);
    }
    stbi_image_free(pixels);
}

namespace LensFlare {
    void CreateFramebuffer(uint32_t screenWidth, uint32_t screenHeight) {
        glCreateFramebuffers(1, &Fbo);
        glCreateTextures(GL_TEXTURE_2D, 1, &ColorBuffer);
        glTextureStorage2D (ColorBuffer, 1, GL_RGBA16F, screenWidth, screenHeight);
        glTextureParameteri(ColorBuffer, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTextureParameteri(ColorBuffer, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTextureParameteri(ColorBuffer, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTextureParameteri(ColorBuffer, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

        glNamedFramebufferTexture(Fbo, GL_COLOR_ATTACHMENT0, ColorBuffer, 0);

        if (glCheckNamedFramebufferStatus(Fbo, GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
            fprintf(stderr, "Lens Flare Framebuffer incomplete\n");
            exit(-1);
        }
    }

    void Init(uint32_t screenWidth, uint32_t screenHeight, const std::string &lensColorPath, const std::string &lensDirtPath, const std::string &starburstPath) {
        CreateFramebuffer(screenWidth, screenHeight);

        float vertices[] = {
            -1.0f,  1.0f, 0.0f, 0.0f, 1.0f,
            -1.0f, -1.0f, 0.0f, 0.0f, 0.0f,
             1.0f,  1.0f, 0.0f, 1.0f, 1.0f,
             1.0f, -1.0f, 0.0f, 1.0f, 0.0f,
        };

        glCreateVertexArrays(1, &Vao);
        glCreateBuffers     (1, &Vbo);

        glNamedBufferData         (Vbo, sizeof(vertices), vertices, GL_STATIC_DRAW);
        glVertexArrayVertexBuffer (Vao, 0, Vbo, 0, 5 * sizeof(float));

        glVertexArrayAttribFormat (Vao, 0, 3, GL_FLOAT, GL_FALSE, 0);
        glEnableVertexArrayAttrib (Vao, 0);
        glVertexArrayAttribFormat (Vao, 1, 2, GL_FLOAT, GL_FALSE, 3 * sizeof(float));
        glEnableVertexArrayAttrib (Vao, 1);
        glVertexArrayAttribBinding(Vao, 0, 0);
        glVertexArrayAttribBinding(Vao, 1, 0);

        LoadLensTexture1D(LensColorTexture, lensColorPath);
        LoadLensTexture2D(LensDirtTexture, lensDirtPath);
        LoadLensTexture2D(StarburstTexture, starburstPath);

        Blur = BlurBuffer(screenWidth, screenHeight);
    }

    void Resize(uint32_t screenWidth, uint32_t screenHeight) {
        GLUtil::DestroyFramebuffer(Fbo);
        GLUtil::DestroyTexture    (ColorBuffer);

        CreateFramebuffer(screenWidth, screenHeight);
        Blur = BlurBuffer(screenWidth, screenHeight);
    }
    
    void Destroy() {
        GLUtil::DestroyFramebuffer(Fbo);
        GLUtil::DestroyTexture    (ColorBuffer);

        GLUtil::DestroyVertexArray (Vao);
        GLUtil::DestroyVertexBuffer(Vbo);

        GLUtil::DestroyTexture(LensColorTexture);
        GLUtil::DestroyTexture(LensDirtTexture);
        GLUtil::DestroyTexture(StarburstTexture);

        Blur.Destroy();
    }

    void ApplyLensFlare(const Shader &BlurShader, const Shader &downSampleShader, const Shader &shader, uint32_t ColorBuffer, uint32_t width, uint32_t height) {
        DownSample.DownSampleSrc(downSampleShader, ColorBuffer, width, height, 8);
        Blur.BlurColorBuffer(BlurShader, DownSample.GetBuffer(), 10);

        shader.Use();
        shader.SetInt("ghostCount", 5);
        shader.SetFloat("ghostSpacing", 0.15f);
        shader.SetFloat("ghostIntensity", 0.5f);
        shader.SetFloat("distortion", 2.0f);
        shader.SetVector3("chromaticDistortion", glm::vec3(-1, 0, 1));
        shader.SetFloat("aspectRatio", (float)width / height);
        shader.SetFloat("haloRadius", 0.35f);
        shader.SetFloat("haloThickness", 0.08f);
        shader.SetInt("flareTexture", 0);
        shader.SetInt("lensColor", 1);

        glBindFramebuffer(GL_FRAMEBUFFER, Fbo);
        glViewport(0, 0, Window::ScreenWidth, Window::ScreenHeight);
        glBindTextureUnit(0, Blur.GetBlurBuffer());
        glBindTextureUnit(1, LensColorTexture);
        glBindVertexArray(Vao);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
        glBindVertexArray(0);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }
}
