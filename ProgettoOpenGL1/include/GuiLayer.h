#pragma once
#include <glm/glm.hpp>

struct GLFWwindow;
class Renderer;

/// Pannello ImGui della visita: legenda comandi, shading, luci, toggle di confronto.
class GuiLayer {
public:
    explicit GuiLayer(GLFWwindow* window);
    ~GuiLayer();
    GuiLayer(const GuiLayer&) = delete;
    GuiLayer& operator=(const GuiLayer&) = delete;

    /// Da chiamare a inizio frame, prima di wantsKeyboard() e draw().
    void beginFrame();

    /// True se ImGui sta usando la tastiera (per esempio un campo di testo).
    bool wantsKeyboard() const;

    /**
     * Scorciatoie per cambiare rendering con il cursore catturato:
     * 1/2/3 shading, B Phong/Blinn-Phong, L illuminazione, T texture.
     */
    void handleShortcuts(GLFWwindow* window, Renderer& renderer);

    /// Costruisce il pannello (tra beginFrame() e render()).
    void draw(Renderer& renderer, bool mouseLookActive,
        const glm::vec3& cameraPosition, bool spectator);

    void render();

private:
    static constexpr int kShortcutCount = 6;
    bool previous_[kShortcutCount] = {};
};
