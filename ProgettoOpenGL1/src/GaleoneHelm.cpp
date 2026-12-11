// --- GaleoneHelm.cpp ---
#include "GaleoneHelm.h"
#include "GaleoneBuilder.h"
#include "config.h"
#include <cmath>

namespace {

    void layoutHelmWheel(Scene& scene, const Helm& helm, float angleDeg) {
        using namespace GaleoneConfig::Helm;
        Object& object = scene.object(helm.object);
        const glm::vec3 hub(0.0f, kWheelHeight, kWheelZ);

        // Barre passanti
        for (std::size_t i = 0; i < helm.bars.size(); ++i) {
            const float a = angleDeg + 180.0f * static_cast<float>(i) / helm.bars.size();
            object.instances[helm.bars[i]].setTRS(
                hub, glm::vec3(0.0f, 0.0f, a),
                glm::vec3(kHandleRadius, kSpokeHalfWidth, kSpokeHalfWidth));
        }

        // Impugnature sul bordo esterno
        for (std::size_t i = 0; i < helm.handles.size(); ++i) {
            const float a = glm::radians(
                angleDeg + 360.0f * static_cast<float>(i) / helm.handles.size());
            const glm::vec3 position =
                hub + kHandleRadius * glm::vec3(std::cos(a), std::sin(a), 0.0f);
            object.instances[helm.handles[i]].setTRS(
                position, glm::vec3(90.0f, 0.0f, 0.0f),
                glm::vec3(0.03f, 0.12f, 0.03f));
        }
    }

} // namespace

void setHelmAngle(Scene& scene, Helm& helm, float angleDeg) {
    if (helm.object == kNoObject) return;
    helm.angleDeg = std::fmod(angleDeg, 360.0f);
    layoutHelmWheel(scene, helm, helm.angleDeg);
}

Helm buildHelm(BuildContext& ctx, const Materials& m) {
    using namespace GaleoneConfig::Helm;
    Scene& scene = ctx.scene;
    const SharedGeometry& geo = ctx.geo;

    Helm helm;
    helm.object = scene.addObject("Timone");
    const std::size_t id = helm.object;

    const std::size_t base = addShapePart(ctx, id, geo.cube, "Basamento", m.woodDark);
    scene.object(id).instances[base].setTRS(
        glm::vec3(0.0f, kBaseHeight * 0.5f, 0.0f), glm::vec3(0.0f),
        glm::vec3(kBaseHalf, kBaseHeight * 0.5f, kBaseHalf));

    const std::size_t axle = addShapePart(ctx, id, geo.cylinder, "Asse", m.brass);
    scene.object(id).instances[axle].setTRS(
        glm::vec3(0.0f, kWheelHeight, 0.3f), glm::vec3(90.0f, 0.0f, 0.0f),
        glm::vec3(0.05f, 0.3f, 0.05f));

    const std::size_t rim = addShapePart(ctx, id, geo.torus, "Cerchio", m.woodLight);
    const float rimScale = kRimRadius / kTorusOuter;
    scene.object(id).instances[rim].setTRS(
        glm::vec3(0.0f, kWheelHeight, kWheelZ), glm::vec3(90.0f, 0.0f, 0.0f),
        glm::vec3(rimScale, kRimThickness, rimScale));

    for (int i = 0; i < kBarCount; ++i)
        helm.bars.push_back(addShapePart(ctx, id, geo.cube,
            "Barra " + std::to_string(i + 1), m.woodLight));

    for (int i = 0; i < kHandleCount; ++i)
        helm.handles.push_back(addShapePart(ctx, id, geo.cylinder,
            "Impugnatura " + std::to_string(i + 1), m.brass));

    layoutHelmWheel(scene, helm, 0.0f);
    scene.object(id).setTRS(kPosition);

    ctx.collisions.addInstance(scene, id, base);
    ctx.collisions.addInstance(scene, id, rim);

    return helm;
}
