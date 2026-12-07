#pragma once
#include "Collision.h"

struct GLFWwindow;
class Camera;

/// Controller della visita in prima persona: tastiera, mouse look e collisioni.
class InputController {
public:
    /// Cattura il cursore e abilita il mouse look. Da chiamare dopo la creazione della finestra.
    void init(GLFWwindow* window);

    /**
     * Aggiorna la camera: rotazione col mouse, movimento WASD (Shift = corsa)
     * scalato con dt e corretto dalle collisioni.
     * TAB rilascia/riprende il cursore, R richiede il reset, ESC chiude.
     */
    void update(GLFWwindow* window, Camera& camera,
        const CollisionWorld& world, float dt);

    /// True una sola volta dopo la pressione di R; il main ripristina lo stato iniziale.
    bool consumeReset();

    bool mouseLookActive() const { return mouseLook_; }

    /// Se true la tastiera e' riservata alla GUI e il movimento e' sospeso.
    void setKeyboardBlocked(bool blocked) { keyboardBlocked_ = blocked; }

private:
    void setMouseLook(GLFWwindow* window, bool enabled);

    CameraBody body_;
    bool mouseLook_ = false;
    bool mouseReady_ = false;   ///< evita il salto al primo campione del mouse
    double lastX_ = 0.0;
    double lastY_ = 0.0;
    bool previousTab_ = false;
    bool previousR_ = false;
    bool resetRequested_ = false;
    bool keyboardBlocked_ = false;
};
