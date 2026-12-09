#include "GuiLayer.h"
#include "Renderer.h"
#include <GLFW/glfw3.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <string>

namespace {
    // Intervalli di movimento delle luci (metri): coprono ponte e dintorni.
    constexpr float kLightMinX = -15.0f, kLightMaxX = 15.0f;
    constexpr float kLightMinY = -2.0f, kLightMaxY = 15.0f;
    constexpr float kLightMinZ = -20.0f, kLightMaxZ = 20.0f;
}

GuiLayer::GuiLayer(GLFWwindow* window) {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    // Nessun file imgui.ini: la posizione del pannello non viene salvata su disco.
    ImGui::GetIO().IniFilename = nullptr;
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330 core");
}

GuiLayer::~GuiLayer() {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}

void GuiLayer::beginFrame() {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}

void GuiLayer::render() {
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

bool GuiLayer::wantsKeyboard() const {
    return ImGui::GetIO().WantCaptureKeyboard;
}

void GuiLayer::handleShortcuts(GLFWwindow* window, Renderer& renderer) {
    const int keys[kShortcutCount] = {
        GLFW_KEY_1, GLFW_KEY_2, GLFW_KEY_3, GLFW_KEY_B, GLFW_KEY_L, GLFW_KEY_T
    };
    // Fronte di salita: un'azione per pressione. Gli stati si aggiornano sempre.
    bool edge[kShortcutCount];
    for (int i = 0; i < kShortcutCount; ++i) {
        const bool down = glfwGetKey(window, keys[i]) == GLFW_PRESS;
        edge[i] = down && !previous_[i];
        previous_[i] = down;
    }
    if (wantsKeyboard()) return;

    RenderSettings& s = renderer.settings;
    if (edge[0]) s.shadingMode = SHADING_FLAT;
    if (edge[1]) s.shadingMode = SHADING_GOURAUD;
    if (edge[2]) s.shadingMode = SHADING_PHONG;
    if (edge[3]) s.specularModel = (s.specularModel == SPECULAR_PHONG)
        ? SPECULAR_BLINN_PHONG : SPECULAR_PHONG;
    if (edge[4]) s.lightingEnabled = !s.lightingEnabled;
    if (edge[5]) s.texturesEnabled = !s.texturesEnabled;
}

void GuiLayer::draw(Renderer& renderer, bool mouseLookActive,
    const glm::vec3& cameraPosition, bool spectator) {
    ImGui::SetNextWindowPos(ImVec2(10.0f, 10.0f), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(390.0f, 720.0f), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowBgAlpha(0.85f);
    ImGui::Begin("Galeone - Controlli");

    // ---- Comandi ----
    ImGui::SeparatorText("Comandi");
    ImGui::BulletText("W A S D: movimento (Shift = corsa)");
    ImGui::BulletText("Mouse: orientamento della vista");
    ImGui::BulletText("F: modalita' spettatore (volo libero)");
    ImGui::BulletText("Spettatore: Spazio sale, Ctrl scende, Shift veloce");
    ImGui::BulletText("TAB: rilascia/riprende il cursore (per usare il pannello)");
    ImGui::BulletText("R: ripristina la visita   ESC: esci");
    ImGui::BulletText("Q/E: gira la ruota del timone");
    ImGui::BulletText("1/2/3: Flat/Gouraud/Phong   B: Phong/Blinn-Phong");
    ImGui::BulletText("L: illuminazione on/off   T: texture on/off");
    if (mouseLookActive)
        ImGui::TextDisabled("Cursore catturato: premere TAB per cliccare il pannello.");
    ImGui::Text("Modalita': %s",
        spectator ? "SPETTATORE (senza collisioni)" : "camminata");
    ImGui::Text("Camera: %.2f, %.2f, %.2f   FPS: %.0f",
        cameraPosition.x, cameraPosition.y, cameraPosition.z,
        ImGui::GetIO().Framerate);

    // ---- Rendering ----
    ImGui::SeparatorText("Rendering");
    RenderSettings& s = renderer.settings;
    const char* shadingNames[] = { "Flat", "Gouraud", "Phong" };
    ImGui::Combo("Shading", &s.shadingMode, shadingNames, 3);
    const char* specularNames[] = { "Phong", "Blinn-Phong" };
    ImGui::Combo("Modello speculare", &s.specularModel, specularNames, 2);
    if (s.specularModel == SPECULAR_BLINN_PHONG)
        ImGui::TextDisabled("Blinn-Phong: shininess ~4x per un riflesso simile a Phong.");
    ImGui::Checkbox("Illuminazione", &s.lightingEnabled);
    ImGui::Checkbox("Texture", &s.texturesEnabled);
    ImGui::SliderFloat("Luce ambientale", &s.ambient, 0.0f, 0.6f);

    bool sky = renderer.skyboxEnabled();
    if (ImGui::Checkbox("Skybox", &sky)) renderer.setSkyboxEnabled(sky);
    bool markers = renderer.showLightMarker();
    if (ImGui::Checkbox("Marcatori delle luci", &markers)) renderer.setShowLightMarker(markers);

    // ---- Luci: un pannello per ogni luce, con X, Y, Z su controlli distinti ----
    ImGui::SeparatorText("Luci");
    for (std::size_t i = 0; i < renderer.lights.size(); ++i) {
        Light& light = renderer.lights[i];
        ImGui::PushID(static_cast<int>(i));
        const std::string title = "Luce " + std::to_string(i + 1);
        if (ImGui::CollapsingHeader(title.c_str(), ImGuiTreeNodeFlags_DefaultOpen)) {
            ImGui::Checkbox("Attiva", &light.enabled);
            ImGui::SliderFloat("X", &light.position.x, kLightMinX, kLightMaxX);
            ImGui::SliderFloat("Y", &light.position.y, kLightMinY, kLightMaxY);
            ImGui::SliderFloat("Z", &light.position.z, kLightMinZ, kLightMaxZ);
            ImGui::ColorEdit3("Colore", &light.color.x);
            ImGui::SliderFloat("Intensita'", &light.intensity, 0.0f, 2.0f);
        }
        ImGui::PopID();
    }

    ImGui::End();
}
