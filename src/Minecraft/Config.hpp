#pragma once

#include <cstdint>
#include <vector>

#include <imgui.h>

#include <Lighting/Shadow.hpp>

#include "Game.hpp"

struct ShadowConfig {
    uint32_t lastShadowResolution = 4096;
    uint32_t shadowResolution = lastShadowResolution;
    bool drawShadows = true;
    std::vector<float> shadowCascadeLevels { 
        ZFAR / 100.0f, ZFAR / 70.0f, ZFAR / 50.0f, ZFAR / 25.0f 
    };

    void HandleConfig(ImFont *fontBig);
};

struct FogConfig {
    int lastFogStartChunk = DEFAULT_VIEW_DISTANCE - 5;
    int lastFogEndChunk = DEFAULT_VIEW_DISTANCE;
    int fogStartChunk = lastFogStartChunk;
    int fogEndChunk = lastFogEndChunk;
    bool fog = true;

    void HandleConfig(ImFont *fontBig);
};

struct HdrConfig {
    bool hdr = true;
    float exposure = 0.5f;

    void HandleConfig(ImFont *fontBig);
};

struct BloomConfig {
    bool bloom = true;
    int totalBlurAmount = 10;
    float bloomIntensity = 0.6f;

    void HandleConfig(ImFont *fontBig);
};

struct GodRayConfig {
    bool godRays = true;
    int samples = 100;
    float decay = 0.96f;
    float density = 0.9f;
    float weight = 0.5f;
    float godRayExposure = 0.3f;

    void HandleConfig(ImFont *fontBig);
};

struct EnvironmentConfig {
    glm::vec3 dirLightDirection = glm::vec3(-0.06f, -0.3f, -0.5f);
    glm::vec3 dirLightAmbient = glm::vec3(0.1f);
    glm::vec3 dirLightDiffuse = glm::vec3(0.85f);
    glm::vec3 dirLightSpecular = glm::vec3(0.1f);
    glm::vec3 sunColor = glm::vec3(1.0f, 1.0f, 1.0f);

    glm::vec3 skyboxTint = glm::vec3(1.0f, 1.0f, 1.0f);
    glm::vec4 grassColor  = glm::vec4(67 / 255.0f, 255 / 255.0f, 32  / 255.0f, 255 / 255.0f);
    glm::vec4 leavesColor = glm::vec4(20 / 255.0f, 156 / 255.0f, 45  / 255.0f, 255 / 255.0f);
    glm::vec4 waterColor  = glm::vec4(12 / 255.0f, 155 / 255.0f, 220 / 255.0f, 200 / 255.0f);

    void HandleConfigLight(ImFont *fontBig);
    void HandleConfigColors();
};

struct NormalMappingConfig {
    float normalStrength = 2.0f;
    bool normalMapping = true;

    void HandleConfig(ImFont *fontBig);
};

struct MsaaConfig {
    bool prevMsaa = true;
    bool msaa = true;

    void HandleConfig(ImFont *fontBig);
};

struct LensFlareConfig {
    bool enabled = true;
    float threshold = 1.0f;
    float intensity = 1.0f;
    int ghostCount = 5;
    float ghostSpacing = 0.35f;
    float ghostIntensity = 0.5f;
    float distortion = 2.0f;
    glm::vec3 chromaticDistortion = glm::vec3(-1, 0, 1);
    float haloRadius = 0.35f;
    float haloThickness = 0.08f;
    float dirtIntensity = 1.0f;
    float starburstIntensity = 1.0f;
    float flareIntensity = 1.0f;

    void HandleConfig(ImFont *fontBig);
};

struct AmbientOcclusionConfig {
    bool enabled = true;

    void HandleConfig(ImFont *fontBig);
};

namespace Config {
    inline ShadowConfig Shadow;
    inline FogConfig Fog;
    inline HdrConfig Hdr;
    inline BloomConfig Bloom;
    inline GodRayConfig GodRay;
    inline EnvironmentConfig Environment;
    inline NormalMappingConfig NormalMapping;
    inline MsaaConfig Msaa;
    inline LensFlareConfig LensFlare;
    inline AmbientOcclusionConfig AmbientOcclusion;

    inline ImFont* MenuFont = NULL;
    inline ImFont* MenuFontBig = NULL;
    inline bool ShouldRenderMenu = false;

    void InitMenu();
    void DisplayMenu();
    void RenderMenu();
    void DestroyMenu();
}
