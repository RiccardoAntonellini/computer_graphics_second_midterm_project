#pragma once
#include "Scene.h"
#include "TextureLibrary.h"
#include "Collision.h"
#include <glm/glm.hpp>
#include <memory>
#include <string>

/// Costanti del galeone (metri) e risorse. Si modificano solo qui.
namespace GaleoneConfig {
    constexpr const char* kDeckTexture = "textures/grey-cement.jpg";   // provvisoria
    constexpr const char* kSeaTexture = "textures/texture_mare.jpg";  // provvisoria

    constexpr float kDeckHalfLength = 11.0f;  // meta' lunghezza (asse Z)
    constexpr float kDeckHalfWidth = 4.0f;   // meta' larghezza (asse X)
    constexpr float kDeckThickness = 0.2f;   // la superficie e' a y = 0
    constexpr float kWallThickness = 0.3f;
    constexpr float kWallHeight = 1.0f;

    /// false: niente piano di mare (si vede solo il cubemap).
    constexpr bool kShowSea = true;

    // Posa iniziale della visita (usata anche dal reset).
    const glm::vec3 kStartPosition(0.0f, 1.7f, 8.0f);
    constexpr float kStartYaw = -90.0f;   // guarda verso -Z (prua)
    constexpr float kStartPitch = 0.0f;
}

/// Aspetto di un solido: colore, risposta speculare e texture con tiling.
struct Paint {
    glm::vec3 color{ 1.0f };
    float specular = 0.1f;
    float shininess = 8.0f;
    std::shared_ptr<Texture2D> texture;
    glm::vec2 tiling{ 1.0f };
};

/// Preset di materiali, caricati una sola volta e riusati da tutte le sezioni.
struct Materials {
    Paint deck;
    Paint wall;
    Paint crate;
    Paint sea;
};

/// Riferimenti condivisi dalle funzioni di costruzione.
struct BuildContext {
    Scene& scene;
    TextureLibrary& textures;
    CollisionWorld& collisions;
    std::size_t cube;   ///< geometria del cubo, condivisa da tutte le scatole
};

/// Carica le texture (un errore e' segnalato e il materiale resta senza texture).
Materials loadMaterials(TextureLibrary& textures);

/// Scatola decorativa: visibile, NON collidabile. Misure in metri, centrata in `center`.
std::size_t addDecor(BuildContext& ctx, const std::string& name,
    const glm::vec3& center, const glm::vec3& size,
    const Paint& paint);

/// Scatola solida: visibile e collidabile (AABB esatto, solo senza rotazioni).
std::size_t addSolid(BuildContext& ctx, const std::string& name,
    const glm::vec3& center, const glm::vec3& size,
    const Paint& paint);

/**
 * Struttura a gradoni (semipiramide): ogni livello e' piu' stretto del precedente
 * (x e z scalati di `shrink`, 0 < shrink < 1) e poggia sul precedente.
 * Tutti i livelli hanno la stessa altezza (baseSize.y).
 * @param baseCenter centro del gradino inferiore
 */
void addStepPyramid(BuildContext& ctx, const std::string& name,
    const glm::vec3& baseCenter, const glm::vec3& baseSize,
    int levels, float shrink, const Paint& paint);

// Sezioni del galeone: per aggiungerne una, nuova funzione e una riga in buildGaleone().
void buildDeck(BuildContext& ctx, const Materials& m);
void buildBulwarks(BuildContext& ctx, const Materials& m);
void buildCrates(BuildContext& ctx, const Materials& m);
void buildSea(BuildContext& ctx, const Materials& m);

/// Costruisce l'intero ponte.
void buildGaleone(BuildContext& ctx);
