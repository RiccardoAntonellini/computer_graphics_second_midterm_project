#pragma once

#include "Scene.h"
#include "Shader.h"
#include "Camera.h"
#include "Geometry.h"
#include "ShapeGenerator.h"
#include "Skybox.h"
#include <vector>

/// Numero massimo di luci. Deve coincidere con MAX_LIGHTS negli shader.
constexpr int kMaxLights = 4;

/// Dove viene valutata l'illuminazione (valori passati allo shader).
enum ShadingMode { SHADING_FLAT = 0, SHADING_GOURAUD = 1, SHADING_PHONG = 2 };

/// Formula del termine speculare.
enum SpecularModel { SPECULAR_PHONG = 0, SPECULAR_BLINN_PHONG = 1 };

/// Sorgente luminosa puntiforme.
struct Light {
    glm::vec3 position{ 0.0f, 5.0f, 0.0f }; ///< coordinate mondo
    glm::vec3 color{ 1.0f };
    float intensity = 1.0f;               ///< moltiplica il colore
    bool enabled = true;
};

/// Impostazioni globali di rendering, modificabili dalla GUI.
struct RenderSettings {
    int shadingMode = SHADING_PHONG;
    int specularModel = SPECULAR_PHONG;
    bool lightingEnabled = true;   ///< false: tutti i materiali senza illuminazione
    bool texturesEnabled = true;   ///< false: texture ignorate
    float ambient = 0.18f;         ///< intensita' della luce ambientale
};

/// Renderer didattico: disegna lo skybox, le istanze della scena e i marcatori delle luci.
class Renderer {
public:
    explicit Renderer(const Shader& shader)
        : shader_(shader), lightMarker_(ShapeGenerator::sphere(16, 10)) {
        resetSettings();
    }

    /// Impostazioni e luci: membri pubblici, la GUI li modifica direttamente.
    RenderSettings settings;
    std::vector<Light> lights;

    /// Ripristina impostazioni e luci ai valori iniziali della visita.
    void resetSettings();

    void draw(const Scene& scene, const Camera& camera, float aspect,
        bool wireframe, bool showAnchor, int selected,
        const glm::mat4* projectionOverride = nullptr,
        int hovered = -1, int selectedPart = -1) const;

    void setAnchorSizePixels(float pixels) {
        anchorSizePixels_ = glm::clamp(pixels, 3.0f, 35.0f);
    }
    float anchorSizePixels() const { return anchorSizePixels_; }

    void setSkyboxEnabled(bool value) { skyboxEnabled_ = value; }
    bool skyboxEnabled() const { return skyboxEnabled_; }

    /// Compatibilita': agisce sulla prima luce.
    void setLightPosition(const glm::vec3& position) {
        if (!lights.empty()) lights[0].position = position;
    }
    glm::vec3 lightPosition() const {
        return lights.empty() ? glm::vec3(0.0f) : lights[0].position;
    }

    void setShowLightMarker(bool value) { showLightMarker_ = value; }
    bool showLightMarker() const { return showLightMarker_; }

    void setLightMarkerRadius(float value) {
        if (value > 0.0f) lightMarkerRadius_ = value;
    }
    float lightMarkerRadius() const { return lightMarkerRadius_; }

private:
    /// Carica luci attive e parametri globali di illuminazione nello shader.
    void uploadLighting() const;

    const Shader& shader_;
    Geometry lightMarker_;
    Skybox skybox_;
    bool skyboxEnabled_ = true;
    float anchorSizePixels_ = 10.0f;
    bool showLightMarker_ = true;
    float lightMarkerRadius_ = 0.15f;
};
