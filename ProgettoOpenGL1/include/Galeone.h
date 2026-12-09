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

    // Mare: texture colore, normal map e animazione.
    constexpr const char* kSeaTexture = "textures/water.jpg";
    constexpr const char* kSeaNormalTexture = "textures/water_normal.jpg";
    constexpr float kSeaTiling = 80.0f;          ///< ripetizioni lungo i 400 m del piano
    constexpr float kSeaNormalStrength = 1.0f;   ///< rilievo; negativo = pendenze invertite
    const glm::vec2 kSeaScroll(0.02f, 0.008f);   ///< scorrimento (tile al secondo)

    // Modelli OBJ: il .mtl e le texture stanno nella stessa cartella dell'OBJ.
    constexpr const char* kBarrelModel = "models/Barrel.obj";
    constexpr const char* kBellModel = "models/Bell.obj";

    // Ponte (il livello su cui si cammina, superficie a y = 0).
    constexpr float kDeckHalfLength = 13.0f;  // meta' lunghezza (asse Z)
    constexpr float kDeckHalfWidth = 4.0f;   // meta' larghezza (asse X)
    constexpr float kDeckThickness = 0.2f;
    constexpr float kWallThickness = 0.3f;
    constexpr float kWallHeight = 1.0f;

    // Scafo: gradoni sotto il ponte, ognuno piu' stretto del precedente.
    constexpr int   kHullLevels = 3;
    constexpr float kHullLevelHeight = 0.8f;
    constexpr float kHullShrink = 0.85f;       // riduzione di x e z a ogni gradone
    constexpr float kHullFirstScaleX = 0.88f;  // primo gradone rispetto al ponte
    constexpr float kHullFirstScaleZ = 0.92f;

    // Castello di prua e cassero.
    constexpr int   kCastleLevels = 2;
    constexpr float kCastleLevelHeight = 0.8f;
    constexpr float kCastleDepth = 3.0f;       // lunghezza lungo Z
    constexpr float kCastleShrink = 0.8f;

    // Bompresso: pezzi in fila verso prua (-Z).
    constexpr int   kBowspritPieces = 4;
    constexpr float kBowspritHeight = 1.3f;    // quota dell'asse
    constexpr float kBowspritStartZ = -(kDeckHalfLength - 1.0f);
    constexpr float kBowspritLength = 2.2f;    // lunghezza del primo pezzo
    constexpr float kBowspritThickness = 0.35f;

    // Alberi: pezzi sovrapposti, piu' sottili e piu' corti verso l'alto.
    constexpr int   kMastPieces = 4;
    constexpr float kMastBaseHeight = 2.5f;    // altezza del primo pezzo
    constexpr float kMastThickness = 0.35f;
    constexpr float kAftMastZ = 2.0f;        // albero di poppa (vela quadra)
    constexpr float kForeMastZ = -7.0f;        // albero di prua (vela triangolare)

    // Timone: posizione della base sul ponte e velocita' della ruota.
    const glm::vec3 kHelmPosition(0.0f, 0.0f, 5.0f);
    constexpr float kHelmTurnSpeed = 90.0f;   // gradi al secondo (tasti Q/E)

    // Supporto della campana (a destra del timone).
    const glm::vec3 kBellStandPosition(1.6f, 0.0f, 5.5f);
    constexpr float kBellStandHeight = 1.7f;
    constexpr float kBellHeight = 0.4f;

    // Barili oltre al primo (x, z): le copie riusano la stessa geometria.
    const glm::vec2 kExtraBarrels[] = {
        glm::vec2(-3.0f,  8.4f), glm::vec2(3.0f,  8.4f), glm::vec2(3.0f,  3.0f),
        glm::vec2(-3.0f, -8.2f), glm::vec2(3.0f, -8.2f), glm::vec2(-3.0f,  1.5f)
    };
    constexpr std::size_t kExtraBarrelCount = 6;

    /// Quota della superficie del mare (sotto il ponte).
    constexpr float kSeaTop = -2.2f;
    /// false: niente piano di mare (si vede solo il cubemap).
    constexpr bool kShowSea = true;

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
    // Opzionali: normal map e scorrimento delle UV (mare).
    std::shared_ptr<Texture2D> normalTexture;
    float normalStrength = 1.0f;
    glm::vec2 scroll{ 0.0f };
};

/// Preset di materiali, caricati una sola volta e riusati da tutte le sezioni.
struct Materials {
    Paint deck;
    Paint wall;
    Paint hull;
    Paint castle;
    Paint crate;
    Paint sea;
    Paint woodDark;
    Paint woodLight;
    Paint brass;
    Paint sail;
};

/// Geometrie condivise: create una volta, istanziate con scale diverse.
/// Convenzioni: cubo [-1,1]^3; cilindro r=1, y in [-1,1];
/// toro R=1, r=0.35 attorno a Y; sfera r=1; piramide con base a y=0 (x,z in [-1,1]) e apice a y=1.
struct SharedGeometry {
    std::size_t cube = 0;
    std::size_t cylinder = 0;
    std::size_t torus = 0;
    std::size_t sphere = 0;
    std::size_t pyramid = 0;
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
 * @param baseCenter centro del gradino iniziale
 * @param direction  +1 costruisce verso l'alto, -1 verso il basso
 * @param solid      true: ogni gradino e' un ostacolo per la camera
 */
void addStepPyramid(BuildContext& ctx, const std::string& name,
    const glm::vec3& baseCenter, const glm::vec3& baseSize,
    int levels, float shrink, const Paint& paint,
    float direction = 1.0f, bool solid = true);

/**
 * Pezzi in fila lungo un asse, ognuno con sezione e lunghezza ridotte
 * (usata per bompresso e alberi).
 * @param start       centro della faccia iniziale del primo pezzo
 * @param axis        0 = X, 1 = Y, 2 = Z
 * @param direction   +1 o -1 lungo l'asse
 * @param size        dimensioni del primo pezzo (size[axis] = lunghezza)
 * @return            punto finale dell'ultimo pezzo
 */
glm::vec3 addTaperedBeam(BuildContext& ctx, const std::string& name,
    const glm::vec3& start, int axis, float direction,
    glm::vec3 size, int count,
    float crossShrink, float lengthShrink,
    const Paint& paint, bool solid);

/// Vela triangolare: piramide schiacciata. baseCenter = centro del lato inferiore.
std::size_t addTriangleSail(BuildContext& ctx, const std::string& name,
    const glm::vec3& baseCenter, float width, float height,
    float thickness, const Paint& paint);

/**
 * Carica un OBJ, lo orienta, lo scala all'altezza richiesta e lo appoggia sul ponte.
 * In caso di errore stampa il messaggio e restituisce kNoObject (la visita continua).
 */
std::size_t addModel(BuildContext& ctx, const ModelSpec& spec);

/// Copia di un Object gia' piazzato (stesse Geometry), con il centro spostato in (x, z).
std::size_t addModelCopy(BuildContext& ctx, std::size_t sourceObject,
    const std::string& name, float x, float z, bool solid);

/// Ruota la ruota del timone ricalcolando il TRS locale di barre e impugnature.
void setHelmAngle(Scene& scene, Helm& helm, float angleDeg);

// Sezioni del galeone: per aggiungerne una, nuova funzione e una riga in buildGaleone().
void buildDeck(BuildContext& ctx, const Materials& m);
void buildHull(BuildContext& ctx, const Materials& m);
void buildBulwarks(BuildContext& ctx, const Materials& m);
void buildCastles(BuildContext& ctx, const Materials& m);
void buildCrates(BuildContext& ctx, const Materials& m);
void buildSea(BuildContext& ctx, const Materials& m);
Helm buildHelm(BuildContext& ctx, const Materials& m);
void buildRudder(BuildContext& ctx, const Materials& m);
void buildBellStand(BuildContext& ctx, const Materials& m);
void buildBowsprit(BuildContext& ctx, const Materials& m);
void buildMasts(BuildContext& ctx, const Materials& m);
void buildModels(BuildContext& ctx);

/// Costruisce l'intero ponte e restituisce lo stato degli elementi animati.
GaleoneState buildGaleone(BuildContext& ctx);
