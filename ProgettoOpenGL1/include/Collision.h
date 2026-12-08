#pragma once
#include <glm/glm.hpp>
#include <cstddef>
#include <vector>

class Scene;

/// Axis-Aligned Bounding Box in coordinate mondo.
struct AABB {
    glm::vec3 min{ 0.0f };
    glm::vec3 max{ 0.0f };
};

/// AABB mondo di una singola Instance (8 vertici dei bounds locali trasformati).
AABB computeInstanceBounds(const Scene& scene, std::size_t objectIndex,
    std::size_t partIndex);

/// AABB mondo dell'unione di tutte le Instance di un Object.
AABB computeObjectBounds(const Scene& scene, std::size_t objectIndex);

/**
 * Volume di ingombro dell'osservatore: cilindro verticale.
 * Le misure sono relative alla posizione degli occhi (camera.position).
 */
struct CameraBody {
    float radius = 0.35f; ///< raggio sul piano XZ
    float below = 1.5f;  ///< distanza dagli occhi ai piedi
    float above = 0.2f;  ///< distanza dagli occhi alla sommita' della testa
};

/// Insieme di ostacoli statici (AABB) e logica di movimento con collisioni.
class CollisionWorld {
public:
    void clear() { boxes_.clear(); }
    std::size_t size() const { return boxes_.size(); }

    /// Aggiunge un AABB gia' espresso in coordinate mondo.
    void add(const AABB& box);

    /// Aggiunge l'AABB mondo di una singola Instance.
    void addInstance(const Scene& scene, std::size_t objectIndex, std::size_t partIndex);

    /// Aggiunge un AABB per ogni Instance di un Object.
    void addObject(const Scene& scene, std::size_t objectIndex);

    /// Aggiunge un solo AABB: l'unione di tutte le Instance (utile per gli OBJ).
    void addBounds(const Scene& scene, std::size_t objectIndex);

    /// True se il cilindro centrato in eye interseca almeno un ostacolo.
    bool intersects(const glm::vec3& eye, const CameraBody& body) const;

    /**
     * Calcola la nuova posizione a partire dallo spostamento desiderato.
     * Lo spostamento e' diviso in sotto-passi; a ogni sotto-passo X e Z sono
     * provati separatamente e accettati solo se non c'e' penetrazione
     * (sliding lungo le pareti). La componente y di delta e' ignorata.
     */
    glm::vec3 move(const glm::vec3& from, const glm::vec3& delta,
        const CameraBody& body) const;

private:
    std::vector<AABB> boxes_;
};
