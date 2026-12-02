#version 450 core
out vec4 fragColor;

in vec2 texCoords;

uniform sampler2D tex;
uniform vec4 color;

void main() {
    vec4 sampled = vec4(1.0, 1.0, 1.0, texture(tex, texCoords).r);
    fragColor = color * sampled;
}

