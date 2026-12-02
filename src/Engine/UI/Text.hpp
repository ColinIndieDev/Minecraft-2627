#pragma once

#include <cstdint>
#include <string>

#include <glm/glm.hpp>

#include <Core/Shader.hpp>

namespace Text {
    struct Letter {
        uint32_t texture = 0;
        glm::vec2 size = glm::vec2(0);
        glm::vec2 bearing = glm::vec2(0);
        uint32_t advance = 0;
    };

    struct Font {
        uint32_t vao = 0, vbo = 0;    
        uint32_t vboCapacity = 0;
        Letter letters[255];
        Font() = default;
        Font(const std::string &path);
        ~Font();
    };

    void RenderText(Font &font, const std::string &text);
    glm::vec2 GetTextSize(const Font &font, const std::string &text);
}
