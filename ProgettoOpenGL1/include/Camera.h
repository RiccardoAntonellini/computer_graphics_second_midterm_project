#pragma once
#include <glm/glm.hpp>

class Camera {
public:
    glm::vec3 position{ 0,4,18 };
    glm::vec3 target{ 0,0,0 };
    glm::vec3 up{ 0,1,0 };
    float fovDegrees = 45.0f;
    glm::mat4 view() const;
    glm::mat4 projection(float aspect) const;
    void orbit(float horizontal, float vertical);
    void zoom(float amount);
    void moveLocal(float forward, float right, float vertical);
    // Free Look: rotazione dello sguardo e movimento sul piano XZ.
    // Non modificano le funzioni preesistenti.
    void rotateFreeLook(float deltaX, float deltaY, float sensitivity);
    void moveFreeLook(float forward, float right, float vertical);

    // ---- Camera in prima persona (visita del ponte) ----

    /// Direzione di sguardo normalizzata (da position verso target).
    glm::vec3 front() const;

    /// Direzione di sguardo proiettata sul piano XZ, normalizzata.
    glm::vec3 flatFront() const;

    /// Destra dell'osservatore sul piano XZ, normalizzata.
    glm::vec3 flatRight() const;

    /**
     * Spostamento desiderato sul piano XZ (y = 0).
     * @param forward distanza lungo flatFront() (negativa = indietro)
     * @param right   distanza lungo flatRight() (negativa = sinistra)
     * Le distanze sono gia' moltiplicate per velocita' e delta time.
     */
    glm::vec3 walkDelta(float forward, float right) const;

    /// Porta la camera in newPosition mantenendo invariata la direzione di sguardo.
    void moveTo(const glm::vec3& newPosition);

    /// Imposta posizione e orientamento (gradi). yaw = -90 guarda verso -Z.
    void setPose(const glm::vec3& newPosition, float yawDegrees, float pitchDegrees);
};
