#pragma once
#include <glm/glm.hpp>
#include <cstddef>

namespace GaleoneConfig {

    namespace Assets {
        constexpr const char* kDeckTexture = "textures/grey-cement.jpg";
        constexpr const char* kSeaTexture = "textures/water.jpg";
        constexpr const char* kSeaNormalTexture = "textures/water_normal.jpg";
        constexpr const char* kBarrelModel = "models/Barrel.obj";
        constexpr const char* kBellModel = "models/Bell.obj";
    }

    namespace Sea {
        constexpr bool      kShowSea = true;
        constexpr float     kSeaTop = -2.2f;  // Quota superficie (sotto il ponte)
        constexpr float     kSeaSize = 400.0f; // Estensione piano X/Z (metri)
        constexpr float     kSeaThickness = 0.1f;
        constexpr float     kSeaTiling = 80.0f;  // Ripetizioni UV lungo i 400 m
        constexpr float     kSeaNormalStrength = 1.0f;   // Intensità rilievo normal map
        const glm::vec2     kSeaScroll(0.02f, 0.008f);   // Velocità scorrimento UV (tile/s)
    }

    namespace Deck {
        constexpr float kHalfLength = 13.0f; // Asse Z (metri)
        constexpr float kHalfWidth = 4.0f;  // Asse X (metri)
        constexpr float kThickness = 0.2f;
        constexpr float kWallThickness = 0.3f;
        constexpr float kWallHeight = 1.0f;
    }

    namespace Hull {
        constexpr int   kLevels = 3;
        constexpr float kLevelHeight = 0.8f;
        constexpr float kShrink = 0.85f;
        constexpr float kFirstScaleX = 0.88f;
        constexpr float kFirstScaleZ = 0.92f;

        constexpr int   kCastleLevels = 2;
        constexpr float kCastleLevelHeight = 0.8f;
        constexpr float kCastleDepth = 3.0f;
        constexpr float kCastleShrink = 0.8f;
    }

    namespace Rigging {
        // Bompresso
        constexpr int   kBowspritPieces = 4;
        constexpr float kBowspritHeight = 1.3f;
        constexpr float kBowspritStartZ = -(Deck::kHalfLength - 1.0f);
        constexpr float kBowspritLength = 2.7f;
        constexpr float kBowspritThickness = 0.55f;

        // Alberi
        constexpr int   kMastPieces = 4;
        constexpr float kMastBaseHeight = 3.2f;
        constexpr float kMastThickness = 0.65f;
        constexpr float kAftMastZ = 2.0f;
        constexpr float kForeMastZ = -7.0f;
    }

    namespace Helm {
        const glm::vec3 kPosition(0.0f, 0.0f, 5.0f);
        constexpr float kTurnSpeed = 90.0f;  // Gradi al secondo (tasti Q/E)
        constexpr float kBaseHeight = 1.3f;
        constexpr float kBaseHalf = 0.25f;
        constexpr float kWheelHeight = 1.05f;
        constexpr float kWheelZ = 0.45f;
        constexpr float kRimRadius = 0.45f;
        constexpr float kRimThickness = 0.2f;
        constexpr float kHandleRadius = 0.58f;
        constexpr float kSpokeHalfWidth = 0.025f;
        constexpr int   kBarCount = 4;      // 4 barre passanti = 8 raggi
        constexpr int   kHandleCount = 8;
        constexpr float kTorusOuter = 1.35f;  // R + r del toro unitario
    }

    namespace Props {
        const glm::vec3 kBellStandPosition(1.6f, 0.0f, 5.5f);
        constexpr float kBellStandHeight = 1.7f;
        constexpr float kBellHeight = 0.4f;

        const glm::vec2 kExtraBarrels[] = {
            glm::vec2(-3.0f,  8.4f), glm::vec2(3.0f,  8.4f), glm::vec2(3.0f,  3.0f),
            glm::vec2(-3.0f, -8.2f), glm::vec2(3.0f, -8.2f), glm::vec2(-3.0f,  1.5f)
        };
        constexpr std::size_t kExtraBarrelCount = 6;
    }

    namespace Camera {
        const glm::vec3 kStartPosition(0.0f, 1.7f, 8.0f);
        constexpr float kStartYaw = -90.0f;
        constexpr float kStartPitch = 0.0f;
    }

} // namespace GaleoneConfig
