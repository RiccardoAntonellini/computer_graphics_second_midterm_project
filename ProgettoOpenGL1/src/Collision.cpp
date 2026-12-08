#include "Collision.h"
#include "Scene.h"
#include <algorithm>
#include <cmath>

namespace {
    /// Lunghezza massima di un sotto-passo: inferiore al raggio, evita il tunneling.
    constexpr float kMaxStep = 0.1f;
}

AABB computeInstanceBounds(const Scene& scene, std::size_t objectIndex,
    std::size_t partIndex) {
    const Instance& part = scene.object(objectIndex).instances.at(partIndex);
    const Geometry& geometry = scene.geometry(part.geometryIndex);
    const glm::mat4 world = scene.worldMatrix(objectIndex, part);
    const glm::vec3 lo = geometry.boundsMin();
    const glm::vec3 hi = geometry.boundsMax();

    // AABB del solido trasformato: min/max degli 8 vertici dei bounds locali.
    AABB box;
    box.min = glm::vec3(1e30f);
    box.max = glm::vec3(-1e30f);
    for (int i = 0; i < 8; ++i) {
        const glm::vec3 corner((i & 1) ? hi.x : lo.x,
            (i & 2) ? hi.y : lo.y,
            (i & 4) ? hi.z : lo.z);
        const glm::vec3 p = glm::vec3(world * glm::vec4(corner, 1.0f));
        box.min = glm::min(box.min, p);
        box.max = glm::max(box.max, p);
    }
    return box;
}

AABB computeObjectBounds(const Scene& scene, std::size_t objectIndex) {
    const std::size_t count = scene.object(objectIndex).instances.size();
    if (count == 0) return AABB{};

    AABB result = computeInstanceBounds(scene, objectIndex, 0);
    for (std::size_t p = 1; p < count; ++p) {
        const AABB b = computeInstanceBounds(scene, objectIndex, p);
        result.min = glm::min(result.min, b.min);
        result.max = glm::max(result.max, b.max);
    }
    return result;
}

void CollisionWorld::add(const AABB& box) {
    boxes_.push_back(box);
}

void CollisionWorld::addInstance(const Scene& scene, std::size_t objectIndex,
    std::size_t partIndex) {
    boxes_.push_back(computeInstanceBounds(scene, objectIndex, partIndex));
}

void CollisionWorld::addObject(const Scene& scene, std::size_t objectIndex) {
    const std::size_t count = scene.object(objectIndex).instances.size();
    for (std::size_t p = 0; p < count; ++p) addInstance(scene, objectIndex, p);
}

void CollisionWorld::addBounds(const Scene& scene, std::size_t objectIndex) {
    boxes_.push_back(computeObjectBounds(scene, objectIndex));
}

bool CollisionWorld::intersects(const glm::vec3& eye, const CameraBody& body) const {
    const float yBottom = eye.y - body.below;
    const float yTop = eye.y + body.above;
    const float r2 = body.radius * body.radius;

    for (const AABB& box : boxes_) {
        // Nessuna sovrapposizione verticale: l'ostacolo e' sotto i piedi o sopra la testa.
        if (box.max.y <= yBottom || box.min.y >= yTop) continue;

        // Punto dell'AABB piu' vicino al centro del cilindro, sul piano XZ.
        const float cx = std::clamp(eye.x, box.min.x, box.max.x);
        const float cz = std::clamp(eye.z, box.min.z, box.max.z);
        const float dx = eye.x - cx;
        const float dz = eye.z - cz;
        if (dx * dx + dz * dz < r2) return true;
    }
    return false;
}

glm::vec3 CollisionWorld::move(const glm::vec3& from, const glm::vec3& delta,
    const CameraBody& body) const {
    const float length = glm::length(glm::vec2(delta.x, delta.z));
    if (length < 1e-6f) return from;

    const int steps = std::max(1, static_cast<int>(std::ceil(length / kMaxStep)));
    const float inv = 1.0f / static_cast<float>(steps);
    const float stepX = delta.x * inv;
    const float stepZ = delta.z * inv;

    glm::vec3 position = from;
    for (int i = 0; i < steps; ++i) {
        glm::vec3 candidate = position;
        candidate.x += stepX;
        if (!intersects(candidate, body)) position = candidate;

        candidate = position;
        candidate.z += stepZ;
        if (!intersects(candidate, body)) position = candidate;
    }
    return position;
}
