#include "GaleoneSections.h"
#include "GaleoneBuilder.h"
#include "config.h"

void buildDeck(BuildContext& ctx, const Materials& m) {
    using namespace GaleoneConfig::Deck;
    addDecor(ctx, "Ponte",
        glm::vec3(0.0f, -kThickness * 0.5f, 0.0f),
        glm::vec3(2 * kHalfWidth, kThickness, 2 * kHalfLength),
        m.deck);
}

void buildHull(BuildContext& ctx, const Materials& m) {
    using namespace GaleoneConfig;
    const glm::vec3 size(2 * Deck::kHalfWidth * Hull::kFirstScaleX,
        Hull::kLevelHeight,
        2 * Deck::kHalfLength * Hull::kFirstScaleZ);
    const glm::vec3 center(0.0f, -Deck::kThickness - Hull::kLevelHeight * 0.5f, 0.0f);
    addStepPyramid(ctx, "Scafo", center, size, Hull::kLevels, Hull::kShrink,
        m.hull, -1.0f, false);
}

void buildBulwarks(BuildContext& ctx, const Materials& m) {
    using namespace GaleoneConfig::Deck;
    const float sideX = kHalfWidth - kWallThickness * 0.5f;
    const float endZ = kHalfLength - kWallThickness * 0.5f;
    const float endWidth = 2 * kHalfWidth - 2 * kWallThickness;
    const float y = kWallHeight * 0.5f;

    addSolid(ctx, "Murata sinistra", glm::vec3(-sideX, y, 0.0f),
        glm::vec3(kWallThickness, kWallHeight, 2 * kHalfLength), m.wall);
    addSolid(ctx, "Murata destra", glm::vec3(sideX, y, 0.0f),
        glm::vec3(kWallThickness, kWallHeight, 2 * kHalfLength), m.wall);
    addSolid(ctx, "Murata prua", glm::vec3(0.0f, y, -endZ),
        glm::vec3(endWidth, kWallHeight, kWallThickness), m.wall);
    addSolid(ctx, "Murata poppa", glm::vec3(0.0f, y, endZ),
        glm::vec3(endWidth, kWallHeight, kWallThickness), m.wall);
}

void buildCastles(BuildContext& ctx, const Materials& m) {
    using namespace GaleoneConfig;
    const float width = 2 * Deck::kHalfWidth - 2 * Deck::kWallThickness;
    const float centerZ = Deck::kHalfLength - Deck::kWallThickness - Hull::kCastleDepth * 0.5f;
    const glm::vec3 size(width, Hull::kCastleLevelHeight, Hull::kCastleDepth);
    const float centerY = Hull::kCastleLevelHeight * 0.5f;

    addStepPyramid(ctx, "Cassero", glm::vec3(0.0f, centerY, centerZ), size,
        Hull::kCastleLevels, Hull::kCastleShrink, m.castle);
    addStepPyramid(ctx, "Castello di prua", glm::vec3(0.0f, centerY, -centerZ), size,
        Hull::kCastleLevels, Hull::kCastleShrink, m.castle);
}

void buildCrates(BuildContext& ctx, const Materials& m) {
    addSolid(ctx, "Cassa grande", glm::vec3(-1.5f, 0.5f, -3.0f), glm::vec3(1.0f), m.crate);
    addSolid(ctx, "Cassa piccola", glm::vec3(1.8f, 0.3f, 1.0f), glm::vec3(0.6f), m.crate);
}

void buildRudder(BuildContext& ctx, const Materials& m) {
    using namespace GaleoneConfig::Deck;
    addDecor(ctx, "Pala del timone",
        glm::vec3(0.0f, -1.0f, kHalfLength + 0.2f),
        glm::vec3(0.18f, 2.6f, 0.8f), m.woodDark);
}

void buildBellStand(BuildContext& ctx, const Materials& m) {
    using namespace GaleoneConfig::Props;
    const glm::vec3& p = kBellStandPosition;

    addSolid(ctx, "Palo campana",
        glm::vec3(p.x, kBellStandHeight * 0.5f, p.z),
        glm::vec3(0.08f, kBellStandHeight, 0.08f), m.woodDark);

    addSolid(ctx, "Traversino campana",
        glm::vec3(p.x - 0.225f, kBellStandHeight + 0.04f, p.z),
        glm::vec3(0.55f, 0.08f, 0.08f), m.woodDark);
}

void buildBowsprit(BuildContext& ctx, const Materials& m) {
    using namespace GaleoneConfig::Rigging;
    addTaperedBeam(ctx, "Bompresso",
        glm::vec3(0.0f, kBowspritHeight, kBowspritStartZ),
        2, -1.0f,
        glm::vec3(kBowspritThickness, kBowspritThickness, kBowspritLength),
        kBowspritPieces, 0.8f, 0.9f, m.woodDark, false);
}

void buildMasts(BuildContext& ctx, const Materials& m) {
    using namespace GaleoneConfig::Rigging;
    const glm::vec3 mastSize(kMastThickness, kMastBaseHeight, kMastThickness);

    glm::vec3 top = addTaperedBeam(ctx, "Albero poppa",
        glm::vec3(0.0f, 0.0f, kAftMastZ),
        1, 1.0f, mastSize, kMastPieces, 0.8f, 0.9f,
        m.woodDark, true);
    const float sailTop = top.y - 1.0f;
    const float sailHeight = 3.5f;
    const float sailWidth = 5.0f;
    const float sailZ = kAftMastZ + 0.25f;
    addDecor(ctx, "Vela quadra",
        glm::vec3(0.0f, sailTop - sailHeight * 0.5f, sailZ),
        glm::vec3(sailWidth, sailHeight, 0.05f), m.sail);
    addDecor(ctx, "Pennone",
        glm::vec3(0.0f, sailTop, sailZ),
        glm::vec3(sailWidth + 0.6f, 0.12f, 0.12f), m.woodLight);

    top = addTaperedBeam(ctx, "Albero prua",
        glm::vec3(0.0f, 0.0f, kForeMastZ),
        1, 1.0f, mastSize, kMastPieces, 0.8f, 0.9f,
        m.woodDark, true);
    const float foreBase = 2.6f;
    const float foreHeight = (top.y - 0.6f) - foreBase;
    addTriangleSail(ctx, "Vela triangolare",
        glm::vec3(0.0f, foreBase, kForeMastZ + 0.25f),
        3.2f, foreHeight, 0.05f, m.sail);
}

void buildModels(BuildContext& ctx) {
    using namespace GaleoneConfig;

    const ModelSpec barrel{
        Assets::kBarrelModel, "Barile 1",
        glm::vec3(2.6f, 0.0f, -4.5f), 0.9f,
        glm::vec3(0.0f), true,
        false, 0.0f, 0.0f
    };

    const ModelSpec bell{
        Assets::kBellModel, "Campana",
        glm::vec3(Props::kBellStandPosition.x - 0.3f,
                  Props::kBellStandHeight - Props::kBellHeight,
                  Props::kBellStandPosition.z),
        Props::kBellHeight,
        glm::vec3(0.0f), true,
        true, 1.0f, 90.0f
    };

    const std::size_t first = addModel(ctx, barrel);
    if (first != kNoObject) {
        for (std::size_t i = 0; i < Props::kExtraBarrelCount; ++i)
            addModelCopy(ctx, first, "Barile " + std::to_string(i + 2),
                Props::kExtraBarrels[i].x, Props::kExtraBarrels[i].y, true);
    }

    addModel(ctx, bell);
}
