#version 450 core

// John Chapmans Pseudo Lens Flare
out vec4 fragColor;

in vec2 texCoords;

uniform sampler2D flareTexture;
uniform sampler1D lensColor;

uniform int ghostCount;
uniform float ghostSpacing;
uniform float ghostIntensity;
uniform float distortion;
uniform vec3 chromaticDistortion;

uniform float aspectRatio;
uniform float haloRadius;
uniform float haloThickness;

vec3 SampleDistorted(vec2 uv, vec2 direction, vec3 amount) {
    vec2 texel = 1.0 / vec2(textureSize(flareTexture, 0));
    vec2 off = direction * texel * distortion;

    return vec3(texture(flareTexture, uv + off * amount.r).r,
                texture(flareTexture, uv + off * amount.g).g,
                texture(flareTexture, uv + off * amount.b).b);
}

vec3 GenHalo() {
    vec2 halo = vec2(0.5) - texCoords;
    halo.x *= aspectRatio;

    float len = length(halo);
    if (len < 0.00001) {
        return vec3(0.0);
    }

    halo /= len;
    halo.x /= aspectRatio;

    vec2 warpedTexCoords = texCoords + halo * haloRadius;
    if (any(lessThan(warpedTexCoords, vec2(0.0))) || any(greaterThan(warpedTexCoords, vec2(1.0)))) {
        return vec3(0.0);
    }

    float d = length((texCoords - vec2(0.5)) / vec2(aspectRatio, 1.0));
    float ringDistance = abs(d - haloRadius);
    float haloWeight = 1.0 - smoothstep(haloThickness * 0.5, haloThickness, ringDistance);

    return texture(flareTexture, warpedTexCoords).rgb * haloWeight;
}

void main() {
    vec2 uv = vec2(1.0) - texCoords;
    vec2 ghostVector = (vec2(0.5) - uv) * ghostSpacing;

    float len = length(ghostVector);
    vec2 direction = len > 0.0001 ? ghostVector / len : vec2(0.0, 1.0);

    vec3 result = vec3(0.0);
    for (int i = 0; i < ghostCount; ++i) {
        vec2 sampleUV = uv + ghostVector * float(i);

        if (any(lessThan(sampleUV, vec2(0.0))) || any(greaterThan(sampleUV, vec2(1.0)))) continue;

        float distanceFromCenter = distance(sampleUV, vec2(0.5));
        float weight = 1.0 - smoothstep(0.0, 0.75, distanceFromCenter);

        vec3 sampleColor = SampleDistorted(sampleUV, direction, chromaticDistortion);
        result += sampleColor * weight;
    }

    float radialDistance = length(uv - vec2(0.5)) / length(vec2(0.5));
    result *= texture(lensColor, radialDistance).rgb;
    result *= ghostIntensity;

    result += GenHalo();

    fragColor = vec4(result, 1.0);
}
