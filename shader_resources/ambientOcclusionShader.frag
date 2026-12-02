#version 450 core
layout (location = 0) out float fragColor;

in vec2 texCoords;

uniform sampler2D depthBuffer;
uniform sampler2D normalBuffer;
uniform sampler2D noiseTexture;

uniform mat4 projection;
uniform vec3 samples[64];
uniform vec2 noiseScale;

const int kernelSize = 64;
const float radius = 2.5;
const float bias = 0.025;

vec3 ReconstructPositionFromDepth(vec2 uv, float depth) {
    vec4 clip = vec4(uv * 2.0 - 1.0, depth * 2.0 - 1.0, 1.0);
    vec4 viewPos = inverse(projection) * clip;
    return viewPos.xyz / viewPos.w;
}

void main() {
    float depth = texture(depthBuffer, texCoords).r;
    vec3 fragPos = ReconstructPositionFromDepth(texCoords, depth);
    vec3 normal = normalize(texture(normalBuffer, texCoords).xyz);
    vec3 randomVec = normalize(texture(noiseTexture, texCoords * noiseScale).xyz);
    vec3 tangent = normalize(randomVec - normal * dot(randomVec, normal));
    vec3 bitangent = cross(normal, tangent);
    mat3 TBN = mat3(tangent, bitangent, normal);
    float occlusion = 0.0;
    for (int i = 0; i < kernelSize; ++i) {
        vec3 samplePos = TBN * samples[i];
        samplePos = fragPos + samplePos * radius;

        vec4 off = vec4(samplePos, 1.0);
        off = projection * off;
        off.xyz /= off.w;
        off.xyz = off.xyz * 0.5 + 0.5;

        float sampleDepthValue = texture(depthBuffer, off.xy).r;
        float sampleDepth = ReconstructPositionFromDepth(off.xy, sampleDepthValue).z;

        float rangeCheck = smoothstep(0.0, 1.0, radius / abs(fragPos.z - sampleDepth));
        occlusion += (sampleDepth >= samplePos.z + bias ? 1.0 : 0.0) * rangeCheck;
    }
    occlusion = 1.0 - (occlusion / kernelSize);
    fragColor = occlusion;
}
