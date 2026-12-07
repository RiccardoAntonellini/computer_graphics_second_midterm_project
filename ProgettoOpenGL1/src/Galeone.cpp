#include "Galeone.h"
#include "Texture2D.h"
#include <exception>
#include <iostream>

namespace {

    /// Carica una texture; in caso di errore segnala e restituisce nullptr.
    std::shared_ptr<Texture2D> loadTexture(TextureLibrary& library, const char* path) {
        try {
            return library.load(path);
        }
        catch (const std::exception& e) {
            std::cerr << "Texture non caricata (" << path << "): " << e.what() << '\n';
            return nullptr;
        }
    }

}

Materials loadMaterials(TextureLibrary& textures) {
    using namespace GaleoneConfig;
    const std::shared_ptr<Texture2D> wood = loadTexture(textures, kDeckTexture);
    const std::shared_ptr<Texture2D> water = loadTexture(textures, kSeaTexture);

    Materials m;

    m.deck.color = glm::vec3(1.0f);
    m.deck.specular = 0.1f;
    m.deck.shininess = 8.0f;
    m.deck.texture = wood;
    m.deck.tiling = glm::vec2(kDeckHalfWidth, kDeckHalfLength);  // ~1 ripetizione ogni 2 m

    m.wall.color = glm::vec3(0.65f, 0.5f, 0.38f);
    m.wall.specular = 0.1f;
    m.wall.shininess = 8.0f;
    m.wall.texture = wood;
    m.wall.tiling = glm::vec2(1.0f);

    m.crate.color = glm::vec3(0.55f, 0.38f, 0.22f);
    m.crate.specular = 0.15f;
    m.crate.shininess = 10.0f;

    m.sea.color = glm::vec3(1.0f);
    m.sea.specular = 0.3f;
    m.sea.shininess = 40.0f;
    m.sea.texture = water;
    m.sea.tiling = glm::vec2(60.0f);

    return m;
}

std::size_t addDecor(BuildContext& ctx, const std::string& name,
    const glm::vec3& center, const glm::vec3& size,
    const Paint& paint) {
    // Scala e posizione ricavate dai bounds della geometria:
    // il risultato occupa esattamente `size` metri centrato in `center`.
    const Geometry& g = ctx.scene.geometry(ctx.cube);
    const glm::vec3 extent = g.boundsMax() - g.boundsMin();
    const glm::vec3 localCenter = 0.5f * (g.boundsMax() + g.boundsMin());
    const glm::vec3 scale = size / extent;

    const std::size_t id = ctx.scene.addObject(name);
    const std::size_t part = ctx.scene.addPart(id, ctx.cube, name);
    Instance& instance = ctx.scene.object(id).instances[part];
    instance.setTRS(center - scale * localCenter, glm::vec3(0.0f), scale);

    instance.useUniformColor = true;
    instance.color = paint.color;
    instance.material.diffuseColor = glm::vec3(1.0f);
    instance.material.specularColor = glm::vec3(paint.specular);
    instance.material.shininess = paint.shininess;
    if (paint.texture) {
        instance.material.useTexture = true;
        instance.material.diffuseTexture = paint.texture;
        instance.material.uvTiling = paint.tiling;
    }
    return id;
}

std::size_t addSolid(BuildContext& ctx, const std::string& name,
    const glm::vec3& center, const glm::vec3& size,
    const Paint& paint) {
    const std::size_t id = addDecor(ctx, name, center, size, paint);
    ctx.collisions.addObject(ctx.scene, id);
    return id;
}

void addStepPyramid(BuildContext& ctx, const std::string& name,
    const glm::vec3& baseCenter, const glm::vec3& baseSize,
    int levels, float shrink, const Paint& paint) {
    glm::vec3 center = baseCenter;
    glm::vec3 size = baseSize;
    for (int i = 0; i < levels; ++i) {
        addSolid(ctx, name + " " + std::to_string(i + 1), center, size, paint);
        center.y += size.y;   // il livello successivo poggia sul precedente
        size.x *= shrink;
        size.z *= shrink;
    }
}

void buildDeck(BuildContext& ctx, const Materials& m) {
    using namespace GaleoneConfig;
    // Il pavimento non e' un ostacolo: il test di collisione ignora cio' che sta sotto i piedi.
    addDecor(ctx, "Ponte",
        glm::vec3(0.0f, -kDeckThickness * 0.5f, 0.0f),
        glm::vec3(2 * kDeckHalfWidth, kDeckThickness, 2 * kDeckHalfLength),
        m.deck);
}

void buildBulwarks(BuildContext& ctx, const Materials& m) {
    using namespace GaleoneConfig;
    const float sideX = kDeckHalfWidth - kWallThickness * 0.5f;
    const float endZ = kDeckHalfLength - kWallThickness * 0.5f;
    const float endWidth = 2 * kDeckHalfWidth - 2 * kWallThickness; // niente sovrapposizioni agli angoli
    const float y = kWallHeight * 0.5f;

    addSolid(ctx, "Murata sinistra", glm::vec3(-sideX, y, 0.0f),
        glm::vec3(kWallThickness, kWallHeight, 2 * kDeckHalfLength), m.wall);
    addSolid(ctx, "Murata destra", glm::vec3(sideX, y, 0.0f),
        glm::vec3(kWallThickness, kWallHeight, 2 * kDeckHalfLength), m.wall);
    addSolid(ctx, "Murata prua", glm::vec3(0.0f, y, -endZ),
        glm::vec3(endWidth, kWallHeight, kWallThickness), m.wall);
    addSolid(ctx, "Murata poppa", glm::vec3(0.0f, y, endZ),
        glm::vec3(endWidth, kWallHeight, kWallThickness), m.wall);
}

void buildCrates(BuildContext& ctx, const Materials& m) {
    // Arredi provvisori: serviranno a verificare le collisioni finche' non arriva il barile OBJ.
    addSolid(ctx, "Cassa grande", glm::vec3(-1.5f, 0.5f, -3.0f), glm::vec3(1.0f), m.crate);
    addSolid(ctx, "Cassa piccola", glm::vec3(1.8f, 0.3f, 1.0f), glm::vec3(0.6f), m.crate);
}

void buildSea(BuildContext& ctx, const Materials& m) {
    // Decorativo: niente collisioni.
    addDecor(ctx, "Mare", glm::vec3(0.0f, -3.0f, 0.0f),
        glm::vec3(400.0f, 0.1f, 400.0f), m.sea);
}

void buildGaleone(BuildContext& ctx) {
    const Materials m = loadMaterials(ctx.textures);

    buildDeck(ctx, m);
    buildBulwarks(ctx, m);
    buildCrates(ctx, m);
    if (GaleoneConfig::kShowSea) buildSea(ctx, m);

    // Esempio di estensione: un cassero a gradoni a poppa, 3 livelli.
    // addStepPyramid(ctx, "Cassero", glm::vec3(0.0f, 0.25f, 9.0f),
    //                glm::vec3(6.0f, 0.5f, 3.0f), 3, 0.7f, m.wall);
}
