#version 450 core
out vec4 fragColor;

in vec2 texCoords;

uniform sampler2D src;
uniform vec2 srcResolution;
uniform int blockSize;

void main() {
    vec2 texel = 1.0 / srcResolution;
    vec2 center = texCoords + vec2(float(blockSize) - 1.0) * 0.5 * texel;

    vec4 sum = vec4(0.0);
    for (int y = 0; y < blockSize; ++y) {
        for (int x = 0; x < blockSize; ++x) {
            vec2 off = vec2(float(x), float(y)) - vec2(float(blockSize) - 1.0) * 0.5 * texel;
            sum += texture(src, center + off);
        }
    }

    vec3 color = sum.rgb / float(blockSize * blockSize);
    fragColor = vec4(color, 1.0);
}
