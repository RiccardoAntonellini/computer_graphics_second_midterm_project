#include "InputController.h"
#include "Camera.h"

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

namespace {
    constexpr float kWalkSpeed = 3.5f;         // metri al secondo
    constexpr float kRunFactor = 1.8f;
    constexpr float kMouseSensitivity = 0.0025f; // radianti per pixel

    bool isDown(GLFWwindow* window, int key) {
        return glfwGetKey(window, key) == GLFW_PRESS;
    }
}

void InputController::init(GLFWwindow* window) {
    setMouseLook(window, true);
}

void InputController::setMouseLook(GLFWwindow* window, bool enabled) {
    mouseLook_ = enabled;
    mouseReady_ = false;
    glfwSetInputMode(window, GLFW_CURSOR,
        enabled ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
    if (glfwRawMouseMotionSupported())
        glfwSetInputMode(window, GLFW_RAW_MOUSE_MOTION,
            enabled ? GLFW_TRUE : GLFW_FALSE);
}

bool InputController::consumeReset() {
    const bool requested = resetRequested_;
    resetRequested_ = false;
    return requested;
}

void InputController::update(GLFWwindow* window, Camera& camera,
    const CollisionWorld& world, float dt) {
    if (isDown(window, GLFW_KEY_ESCAPE)) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
        return;
    }

    // Comandi a pressione singola (rilevamento del fronte).
    if (!keyboardBlocked_) {
        const bool tab = isDown(window, GLFW_KEY_TAB);
        if (tab && !previousTab_) setMouseLook(window, !mouseLook_);
        previousTab_ = tab;

        const bool r = isDown(window, GLFW_KEY_R);
        if (r && !previousR_) resetRequested_ = true;
        previousR_ = r;
    }

    // Rotazione: indipendente dal movimento e attiva anche contro un ostacolo.
    if (mouseLook_) {
        double x = 0.0, y = 0.0;
        glfwGetCursorPos(window, &x, &y);
        if (mouseReady_) {
            camera.rotateFreeLook(static_cast<float>(x - lastX_),
                static_cast<float>(y - lastY_),
                kMouseSensitivity);
        }
        lastX_ = x;
        lastY_ = y;
        mouseReady_ = true;
    }

    if (keyboardBlocked_) return;

    // Direzione desiderata: x = avanti/indietro, y = destra/sinistra.
    glm::vec2 direction(0.0f);
    if (isDown(window, GLFW_KEY_W)) direction.x += 1.0f;
    if (isDown(window, GLFW_KEY_S)) direction.x -= 1.0f;
    if (isDown(window, GLFW_KEY_D)) direction.y += 1.0f;
    if (isDown(window, GLFW_KEY_A)) direction.y -= 1.0f;
    if (glm::dot(direction, direction) == 0.0f) return;

    // Normalizzazione: in diagonale la velocita' non aumenta.
    direction = glm::normalize(direction);
    const float speed = kWalkSpeed *
        (isDown(window, GLFW_KEY_LEFT_SHIFT) ? kRunFactor : 1.0f);
    const float step = speed * dt; // distanza = velocita' * delta time

    const glm::vec3 desired = camera.walkDelta(direction.x * step, direction.y * step);
    camera.moveTo(world.move(camera.position, desired, body_));
}
