#include "Text.hpp"

#include <unistd.h>

#include <ft2build.h>
#include FT_FREETYPE_H

#include <GL/GLUtil.hpp>

namespace Text {
    Font::Font(const std::string &path) {
        FT_Library ft;
        if (FT_Init_FreeType(&ft)) {
            fprintf(stderr, "Cannot load Freetype Library\n");
            exit(-1);
        }

        FT_Face face;
        if (FT_New_Face(ft, path.c_str(), 0, &face)) {
            fprintf(stderr, "Cannot load font at path: %s\n", path.c_str());
            exit(-1);
        }
        FT_Set_Pixel_Sizes(face, 0, 48);

        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        for (uint8_t c = 0; c < 255; ++c) {
            if (FT_Load_Char(face, c, FT_LOAD_RENDER)) {
                fprintf(stderr, "Failed to load glyph\n");
                continue;
            }

            uint32_t texture = 0;
            glCreateTextures   (GL_TEXTURE_2D, 1, &texture);
            glTextureStorage2D (texture, 1, GL_R8, face->glyph->bitmap.width, face->glyph->bitmap.rows);
            glTextureSubImage2D(texture, 0, 0, 0, face->glyph->bitmap.width, face->glyph->bitmap.rows, GL_RED, GL_UNSIGNED_BYTE, face->glyph->bitmap.buffer);
            glTextureParameteri(texture, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
            glTextureParameteri(texture, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
            glTextureParameteri(texture, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            glTextureParameteri(texture, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

            letters[c].texture = texture;
            letters[c].size = glm::vec2(face->glyph->bitmap.width, face->glyph->bitmap.rows);
            letters[c].bearing = glm::vec2(face->glyph->bitmap_left, face->glyph->bitmap_top);
            letters[c].advance = (uint32_t)face->glyph->advance.x;
        }
        glPixelStorei(GL_UNPACK_ALIGNMENT, 4);

        glCreateVertexArrays(1, &vao);
        glCreateBuffers     (1, &vbo);

        constexpr size_t initialChars = 64;
        vboCapacity = initialChars * 6 * 4 * sizeof(float);

        glVertexArrayVertexBuffer (vao, 0, vbo, 0, sizeof(float) * 4);
        glNamedBufferData(vbo, vboCapacity, NULL, GL_DYNAMIC_DRAW);

        glVertexArrayAttribFormat (vao, 0, 4, GL_FLOAT, GL_FALSE, 0);
        glEnableVertexArrayAttrib (vao, 0);
        glVertexArrayAttribBinding(vao, 0, 0);

        FT_Done_Face(face);
        FT_Done_FreeType(ft);
    }

    Font::~Font() {
        GLUtil::DestroyVertexArray(vao);
        GLUtil::DestroyVertexBuffer(vbo);

        for (auto &letter : letters) {
            GLUtil::DestroyTexture(letter.texture);
        }
    }

    void RenderText(Font &font, const std::string &text) {
        if (text.empty()) return;

        std::vector<float> verts;
        verts.reserve(text.size() * 6 * 4);

        float curPosX = 0.0f;
        for (char c : text) {
            uint8_t idx = static_cast<uint8_t>(c);
            const Letter &l = font.letters[idx];

            float xPos = curPosX + l.bearing.x;
            float yPos = font.letters['H'].bearing.y - l.bearing.y;

            if (l.texture != 0 && l.size.x > 0.0f && l.size.y > 0.0f) {
                // Hinweis: Wenn du pro Zeichen eigene Texturen bindest, brauchst du einen Draw-Call pro Zeichen
                // oder eine Textur/Atlas. Für einen schnellen Test mit einem VBO:
                std::vector<float> quad = {
                    xPos,            yPos + l.size.y, 0.0f, 1.0f,
                    xPos,            yPos,            0.0f, 0.0f,
                    xPos + l.size.x, yPos,            1.0f, 0.0f,
                    xPos,            yPos + l.size.y, 0.0f, 1.0f,
                    xPos + l.size.x, yPos,            1.0f, 0.0f,
                    xPos + l.size.x, yPos + l.size.y, 1.0f, 1.0f
                };

                size_t neededBytes = quad.size() * sizeof(float);
                if (neededBytes > font.vboCapacity) {
                    font.vboCapacity = neededBytes * 2;
                    glNamedBufferData(font.vbo, font.vboCapacity, nullptr, GL_DYNAMIC_DRAW);
                }

                glBindTextureUnit(0, l.texture);
                glBindVertexArray(font.vao);
                glNamedBufferSubData(font.vbo, 0, neededBytes, quad.data());
                glDrawArrays(GL_TRIANGLES, 0, 6);
                glBindVertexArray(0);
            }

            curPosX += static_cast<float>(l.advance >> 6);
        }
    }

    glm::vec2 GetTextSize(const Font &font, const std::string &text) {
        float width = 0.0f;
        float height = 0.0f;
        float maxAboveBase = 0.0f;
        float maxBelowBase = 0.0f;

        for (char c : text) {
            Letter l = font.letters[c];
            float h = l.size.y;
            maxAboveBase = fmax(maxAboveBase, l.bearing.y);
            maxBelowBase = fmax(maxBelowBase, h - l.bearing.y);
            width += (float)(l.advance >> 6);
        }
        height = maxAboveBase + maxBelowBase;
        return glm::vec2(width, height);
    }
}
