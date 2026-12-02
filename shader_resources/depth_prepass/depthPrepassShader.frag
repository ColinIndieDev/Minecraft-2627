#version 450 core
out vec4 normalBuffer;

in vec2 texCoords;
flat in int texID;
in vec3 normal;

uniform sampler2DArray tex;

#define BLOCK_TEXTURE_OAK_LEAVES_SIDE    6
#define BLOCK_TEXTURE_WATER              8
#define BLOCK_TEXTURE_SPRUCE_LEAVES_SIDE 12

void main() {
    if (texID == BLOCK_TEXTURE_OAK_LEAVES_SIDE || texID == BLOCK_TEXTURE_SPRUCE_LEAVES_SIDE) {
        if (texture(tex, vec3(texCoords, texID)).a < 0.1) discard;
    } else if (texID == BLOCK_TEXTURE_WATER) {
        discard;
    }

    normalBuffer = vec4(normal * 0.5 + 0.5, 1.0);
}
