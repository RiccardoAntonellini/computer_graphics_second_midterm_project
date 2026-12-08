#pragma once
#include "Scene.h"
#include "TextureLibrary.h"
#include "Collision.h"
#include <glm/glm.hpp>
#include <cstddef>
#include <memory>
#include <string>
#include <vector>

/// Costanti del galeone (metri) e risorse. Si modificano solo qui.
namespace GaleoneConfig {
    constexpr const char* kDeckTexture = "textures/grey-cement.jpg";   // provvisoria
    constexpr const char* kSeaTexture = "textures/texture_mare.jpg";  // provvisoria

    // Modelli OBJ: il .mtl e le texture stanno nella stessa cartella dell'OBJ.
    constexpr const char* kBarrelModel = "models/Barrel.obj";    // da adattare
    constexpr const char* kBellModel = "models/Bell.obj";   // da adattare

    constexpr float kDeckHalfLength = 11.0f;  // meta' lunghezza (asse Z)
    constexpr float kDeckHalfWidth = 4.0f;   // meta' larghezza (asse X)
    constexpr float kDeckThickness = 0.2f;   // la superficie e' a y = 0
    constexpr float kWallThickness = 0.3f;
    constexpr float kWallHeight = 1.0f;

    /// false: niente piano di mare (si vede solo il cubemap).
    constexpr bool kShowSea = true;

    // Timone: posizione della base sul ponte e velocita' della ruota.
    const glm::vec3 kHelmPosition(0.0f, 0.0f, 5.0f);
    constexpr float kHelmTurnSpeed = 90.0f;   // gradi al secondo (tasti Q/E)

    // Posa iniziale della visita (usata anche dal reset).
    const glm::vec3 kStartPosition(0.0f, 1.7f, 8.0f);
    constexpr float kStartYaw = -90.0f;   // guarda verso -Z (prua)
    constexpr float kStartPitch = 0.0f;
}

/// Valore restituito quando un oggetto non e' stato creato (per esempio OBJ mancante).
constexpr std::size_t kNoObject = static_cast<std::size_t>(-1);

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
    Paint woodDark;
    Paint woodLight;
    Paint brass;
};

/// Geometrie condivise: create una volta, istanziate con scale diverse.
/// Convenzioni: cubo [-1,1]^3; cilindro r=1, y in [-1,1];
/// toro R=1, r=0.35 attorno a Y; sfera r=1.
struct SharedGeometry {
    std::size_t cube = 0;
    std::size_t cylinder = 0;
    std::size_t torus = 0;
    std::size_t sphere = 0;
};

/// Riferimenti condivisi dalle funzioni di costruzione.
struct BuildContext {
    Scene& scene;
    TextureLibrary& textures;
    CollisionWorld& collisions;
    SharedGeometry geo;
};

/// Timone: indici delle parti che ruotano con la ruota.
struct Helm {
    std::size_t object = kNoObject;
    std::vector<std::size_t> bars;      ///< 4 barre passanti dal mozzo (8 raggi)
    std::vector<std::size_t> handles;   ///< 8 impugnature
    float angleDeg = 0.0f;
};

/// Stato degli elementi animati o ripristinabili del galeone.
struct GaleoneState {
    Helm helm;
};

/// Descrizione di un modello OBJ da piazzare sul ponte.
struct ModelSpec {
    const char* path;
    const char* name;
    glm::vec3 position;      ///< x, z del centro; y = quota della base
    float height;            ///< altezza finale in metri
    glm::vec3 rotationDeg;   ///< orientamento (gradi attorno a X, Y, Z)
    bool solid;              ///< true: ostacolo per la camera (un AABB)
    bool overrideSpecular;   ///< true: forza speculare e shininess del .mtl
    float specular;
    float shininess;
};

/// Carica le texture (un errore e' segnalato e il materiale resta senza texture).
Materials loadMaterials(TextureLibrary& textures);

/// Applica un Paint a una Instance.
void applyPaint(Instance& instance, const Paint& paint);

/// Aggiunge a un Object composto una parte con geometria e Paint. TRS locale da impostare dopo.
std::size_t addShapePart(BuildContext& ctx, std::size_t objectId, std::size_t geometry,
    const std::string& name, const Paint& paint);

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

/**
 * Carica un OBJ, lo orienta, lo scala all'altezza richiesta e lo appoggia sul ponte.
 * In caso di errore stampa il messaggio e restituisce kNoObject (la visita continua).
 */
std::size_t addModel(BuildContext& ctx, const ModelSpec& spec);

/// Ruota la ruota del timone ricalcolando il TRS locale di barre e impugnature.
void setHelmAngle(Scene& scene, Helm& helm, float angleDeg);

// Sezioni del galeone: per aggiungerne una, nuova funzione e una riga in buildGaleone().
void buildDeck(BuildContext& ctx, const Materials& m);
void buildBulwarks(BuildContext& ctx, const Materials& m);
void buildCrates(BuildContext& ctx, const Materials& m);
void buildSea(BuildContext& ctx, const Materials& m);
Helm buildHelm(BuildContext& ctx, const Materials& m);
void buildModels(BuildContext& ctx);

/// Costruisce l'intero ponte e restituisce lo stato degli elementi animati.
GaleoneState buildGaleone(BuildContext& ctx);
