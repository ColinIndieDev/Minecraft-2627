#include "Config.hpp"
#include "imgui.h"

#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include <Core/Window.hpp>
#include <Performance/HeapTracker.hpp>
#include <Performance/StackTracker.hpp>
#include <Lighting/Shadow.hpp>

void ShadowConfig::HandleConfig(ImFont *fontBig) {
    ImGui::PushFont(fontBig);
    ImGui::Text("Shadows");
    ImGui::PopFont();
    ImGui::Checkbox("Enable##1", &drawShadows);
    ImGui::SliderInt("Resolution", (int *)&shadowResolution, 128, 16384);
    if (shadowResolution != lastShadowResolution) {
        DirectionalShadow::Resize(shadowResolution, shadowCascadeLevels.size() + 1);
        lastShadowResolution = shadowResolution;
    }
}

void FogConfig::HandleConfig(ImFont *fontBig) {
    ImGui::PushFont(fontBig);
    ImGui::Text("Fog");
    ImGui::PopFont();
    ImGui::Checkbox("Enable##2", &fog);
    ImGui::Text("Fog Start");
    ImGui::SliderInt("Chunks##2", &fogStartChunk, 0, Game::viewDistance);
    if (fogStartChunk != lastFogStartChunk) {
        lastFogStartChunk = fogStartChunk;
    }
    ImGui::Text("Fog End");
    ImGui::SliderInt("Chunks##3", &fogEndChunk, fogStartChunk, Game::viewDistance);
    if (fogEndChunk != lastFogEndChunk) {
        lastFogEndChunk = fogEndChunk;
    }
}

void NormalMappingConfig::HandleConfig(ImFont *fontBig) {
    ImGui::PushFont(fontBig);
    ImGui::Text("Normal Mapping");
    ImGui::PopFont();
    ImGui::Checkbox("Enable##3", &normalMapping);
    ImGui::SliderFloat("Normal Strength", &normalStrength, 0.0f, 2.0f);
}

void MsaaConfig::HandleConfig(ImFont *fontBig) {
    ImGui::PushFont(fontBig);
    ImGui::Text("Anti Aliasing");
    ImGui::PopFont();
    ImGui::Checkbox("MSAA", &msaa);
    if (msaa != prevMsaa) {
        if (msaa) {
            glEnable(GL_MULTISAMPLE);
        } else {
            glDisable(GL_MULTISAMPLE);
        }
        prevMsaa = msaa;
    }
}

void EnvironmentConfig::HandleConfigLight(ImFont *fontBig) {
    ImGui::PushFont(fontBig);
    ImGui::Text("Directional Light");
    ImGui::PopFont();

    ImGui::SliderFloat3("Direction", (float *)&dirLightDirection, -1.0f, 1.0f);
    ImGui::ColorEdit3("Ambient Color", (float *)&dirLightAmbient, ImGuiColorEditFlags_DisplayRGB);
    ImGui::ColorEdit3("Diffuse Color", (float *)&dirLightDiffuse, ImGuiColorEditFlags_DisplayRGB);
    ImGui::ColorEdit3("Specular Color", (float *)&dirLightSpecular, ImGuiColorEditFlags_DisplayRGB);

    ImGui::PushFont(fontBig);
    ImGui::Text("Sun");
    ImGui::PopFont();

    ImGui::ColorEdit3("Sun Color", (float *)&sunColor, ImGuiColorEditFlags_DisplayRGB);
}

void EnvironmentConfig::HandleConfigColors() {
    ImGui::ColorEdit4("Water Color", (float *)&waterColor, ImGuiColorEditFlags_DisplayRGB);
    ImGui::ColorEdit4("Leaves Color", (float *)&leavesColor, ImGuiColorEditFlags_DisplayRGB);
    ImGui::ColorEdit4("Grass Color", (float *)&grassColor, ImGuiColorEditFlags_DisplayRGB);
    ImGui::ColorEdit4("Skybox Tint", (float *)&skyboxTint, ImGuiColorEditFlags_DisplayRGB);
}

void HdrConfig::HandleConfig(ImFont *fontBig) {
    ImGui::PushFont(fontBig);
    ImGui::Text("HDR");
    ImGui::PopFont();

    ImGui::Checkbox("Enable##0", &hdr);
    ImGui::SliderFloat("Exposure##0", &exposure, 0.0f, 10.0f);
}

void BloomConfig::HandleConfig(ImFont *fontBig) {
    ImGui::PushFont(fontBig);
    ImGui::Text("Bloom");
    ImGui::PopFont();

    ImGui::Checkbox("Enable##4", &bloom);
    ImGui::SliderFloat("Intensity", &bloomIntensity, 0.0f, 3.0f);
    ImGui::SliderInt("Blur Amount", &totalBlurAmount, 1, 100);
}

void GodRayConfig::HandleConfig(ImFont *fontBig) {
    ImGui::PushFont(fontBig);
    ImGui::Text("Godrays");
    ImGui::PopFont();

    ImGui::Checkbox("Enable##5", &godRays);
    ImGui::SliderInt("Samples", &samples, 10, 1000);
    ImGui::SliderFloat("Decay", &decay, 0.0f, 2.0f);
    ImGui::SliderFloat("Density", &density, 0.0f, 2.0f);
    ImGui::SliderFloat("Weight", &weight, 0.0f, 2.0f);
    ImGui::SliderFloat("Exposure##1", &godRayExposure, 0.0f, 2.0f);
}

void LensFlareConfig::HandleConfig(ImFont *fontBig) {
    ImGui::PushFont(fontBig);
    ImGui::Text("Lens Flare (John Chapman)");
    ImGui::PopFont();

    ImGui::Checkbox("Enable##6", &enabled);
    ImGui::SliderFloat("Flare Intensity", &flareIntensity, 0.0f, 10.0f);
    ImGui::SliderFloat("Lens Dirt Intensity", &dirtIntensity, 0.0f, 10.0f);
    ImGui::SliderFloat("Starburst Intensity", &starburstIntensity, 0.0f, 10.0f);
    ImGui::SliderFloat("Bright Threshold", &threshold, 0.0f, 10.0f);
    ImGui::SliderFloat("Bright Intensity", &intensity, 0.0f, 10.0f);
    ImGui::SliderInt("Ghost Count", &ghostCount, 0, 10);
    ImGui::SliderFloat("Ghost Spacing", &ghostSpacing, 0.0f, 10.0f);
    ImGui::SliderFloat("Ghost Intensity", &ghostIntensity, 0.0f, 10.0f);
    ImGui::SliderFloat("Distortion", &distortion, 0.0f, 10.0f);
    ImGui::SliderFloat3("Chromatic Distortion", (float *)&chromaticDistortion, -10.0f, 10.0f);
    ImGui::SliderFloat("Halo Radius", &haloRadius, 0.0f, 10.0f);
    ImGui::SliderFloat("Halo Thickness", &haloRadius, 0.0f, 10.0f);
}

void AmbientOcclusionConfig::HandleConfig(ImFont *fontBig) {
    ImGui::PushFont(fontBig);
    ImGui::Text("Ambient Occlusion (SSAO)");
    ImGui::PopFont();

    ImGui::Checkbox("Enable##7", &enabled);
}

namespace Config {
    void InitMenu() {
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGui::StyleColorsDark();
        ImGui_ImplGlfw_InitForOpenGL(Window::WindowPtr, true);
        ImGui_ImplOpenGL3_Init("#version 450");

        ImGuiIO& io = ImGui::GetIO();
        MenuFont = io.Fonts->AddFontFromFileTTF("assets/fonts/Minecraft.ttf", 14.0f);
        MenuFontBig = io.Fonts->AddFontFromFileTTF("assets/fonts/Minecraft.ttf", 21.0f);
    }

    void DisplayMenu() {
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        if (ShouldRenderMenu) {
            if (ImGui::Begin("Configuration")) {
                if (ImGui::CollapsingHeader("General")) {
                    ImGui::PushFont(MenuFont);

                    Shadow.HandleConfig(MenuFontBig);

                    ImGui::PushFont(MenuFontBig);
                    ImGui::Text("Render Distance");
                    ImGui::PopFont();
                    ImGui::SliderInt("Chunks##1", &Game::viewDistance, 2, 256);

                    Fog.HandleConfig(MenuFontBig);

                    NormalMapping.HandleConfig(MenuFontBig);

                    Msaa.HandleConfig(MenuFontBig);

                    AmbientOcclusion.HandleConfig(MenuFontBig);

                    ImGui::PopFont();
                }

                if (ImGui::CollapsingHeader("Lighting")) {
                    ImGui::PushFont(MenuFont);

                    Environment.HandleConfigLight(MenuFontBig);

                    Hdr.HandleConfig(MenuFontBig);

                    Bloom.HandleConfig(MenuFontBig);

                    GodRay.HandleConfig(MenuFontBig);

                    LensFlare.HandleConfig(MenuFontBig);

                    ImGui::PopFont();
                }

                if (ImGui::CollapsingHeader("Colors")) {
                    ImGui::PushFont(MenuFont);

                    Environment.HandleConfigColors();

                    ImGui::PopFont();
                }
            }
            ImGui::End();
            
            if (ImGui::Begin("Profiler")) {
                ImGui::PushFont(MenuFont);

                ImGui::PushFont(MenuFontBig);
                ImGui::Text("Performance");
                ImGui::PopFont();

                {
                    static float frames[300] = {0};
                    static int frameIndex = 0;

                    if (frameIndex == 300 - 1) {
                        memcpy(frames, frames + 1, (300 - 1) * sizeof(float));
                    } else {
                        frameIndex++;
                    }
                    frames[frameIndex] = Window::Fps;
                    ImGui::PlotHistogram("FPS History", frames, 300, 0, NULL, 0.0f, 300.0f, ImVec2(300, 100));
                }

                ImGui::Text("FPS: %d", Window::Fps);
                ImGui::Text("Last frame: %.1fms", Window::Dt * 1000.0f);
                ImGui::PushFont(MenuFontBig);
                ImGui::Text("Memory");
                ImGui::PopFont();
                ImGui::Text("Heap memory (current): %zu MiB", HeapTrack::cur / 1024 / 1024);
                ImGui::Text("Heap memory (peak): %zu MiB", HeapTrack::peak / 1024 / 1024);
                ImGui::Text("Stack memory (current): %.3f MiB", StackTracker::GetStackUsage() / 1024.0 / 1024.0);

                pthread_mutex_lock(&Game::workerMutex);
                uint64_t chunkStats[6] = {0};
                for (auto &[pos, chunk] : Game::chunks) {
                    chunkStats[(uint32_t)chunk.genState]++;
                }

                ImGui::PushFont(MenuFontBig);
                ImGui::Text("Chunks");
                ImGui::PopFont();
                ImGui::Text("Terrain generated: %zu", chunkStats[0]);
                ImGui::Text("Queued: %zu", chunkStats[1]);
                ImGui::Text("Building: %zu", chunkStats[2]);
                ImGui::Text("Ready to upload: %zu", chunkStats[3]);
                ImGui::Text("Dirty: %zu", chunkStats[5]);
                ImGui::Text("Ready: %zu", chunkStats[4]);
                ImGui::Text("Total: %zu", Game::chunks.size());
                pthread_mutex_unlock(&Game::workerMutex);
                
                ImGui::PopFont();
            }
            ImGui::End();
        }
        ImGui::Render();
    }

    void RenderMenu() {
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    }

    void DestroyMenu() {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();
    }
}
