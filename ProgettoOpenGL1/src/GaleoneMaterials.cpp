#include "GaleoneMaterials.h"
#include "config.h"
#include <exception>
#include <iostream>

std::shared_ptr<Texture2D> loadTextureSafe(TextureLibrary& library, const char* path) {
    try {
        return library.load(path);
    }
    catch (const std::exception& e) {
        std::cerr << "Texture non caricata (" << path << "): " << e.what() << '\n';
        return nullptr;
    }
}

Materials loadMaterials(TextureLibrary& textures) {
    using namespace GaleoneConfig;
    const std::shared_ptr<Texture2D> wood = loadTextureSafe(textures, Assets::kDeckTexture);

    Materials m;

    m.deck.color = glm::vec3(1.0f);
    m.deck.specular = 0.1f;
    m.deck.shininess = 8.0f;
    m.deck.texture = wood;
    m.deck.tiling = glm::vec2(Deck::kHalfWidth, Deck::kHalfLength);

    m.wall.color = glm::vec3(0.65f, 0.5f, 0.38f);
    m.wall.specular = 0.1f;
    m.wall.shininess = 8.0f;
    m.wall.texture = wood;
    m.wall.tiling = glm::vec2(1.0f);

    m.hull.color = glm::vec3(0.45f, 0.32f, 0.20f);
    m.hull.specular = 0.08f;
    m.hull.shininess = 10.0f;
    m.hull.texture = wood;
    m.hull.tiling = glm::vec2(2.0f, 6.0f);

    m.castle.color = glm::vec3(0.60f, 0.45f, 0.30f);
    m.castle.specular = 0.1f;
    m.castle.shininess = 8.0f;
    m.castle.texture = wood;
    m.castle.tiling = glm::vec2(4.0f, 1.0f);

    m.crate.color = glm::vec3(0.55f, 0.38f, 0.22f);
    m.crate.specular = 0.15f;
    m.crate.shininess = 10.0f;

    // Nota: m.sea viene configurato nel modulo isolato GaleoneSea.cpp

    m.woodDark.color = glm::vec3(0.32f, 0.20f, 0.10f);
    m.woodDark.specular = 0.08f;
    m.woodDark.shininess = 12.0f;
    m.woodDark.texture = wood;

    m.woodLight.color = glm::vec3(0.70f, 0.50f, 0.28f);
    m.woodLight.specular = 0.12f;
    m.woodLight.shininess = 16.0f;
    m.woodLight.texture = wood;

    m.brass.color = glm::vec3(0.85f, 0.64f, 0.22f);
    m.brass.specular = 0.9f;
    m.brass.shininess = 80.0f;

    m.sail.color = glm::vec3(0.96f, 0.95f, 0.90f);
    m.sail.specular = 0.02f;
    m.sail.shininess = 4.0f;

    return m;
}

void applyPaint(Instance& instance, const Paint& paint) {
    instance.useUniformColor = true;
    instance.color = paint.color;
    instance.material.diffuseColor = glm::vec3(1.0f);
    instance.material.specularColor = glm::vec3(paint.specular);
    instance.material.shininess = paint.shininess;

    if (paint.texture) {
        instance.material.useTexture = true;
        instance.material.diffuseTexture = paint.texture;
    }

    instance.material.uvTiling = paint.tiling;
    instance.material.uvScroll = paint.scroll;

    if (paint.normalTexture) {
        instance.material.useNormalMap = true;
        instance.material.normalTexture = paint.normalTexture;
        instance.material.normalStrength = paint.normalStrength;
    }
}
