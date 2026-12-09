#include "Galeone.h"
#include "ObjLoader.h"
#include "Texture2D.h"
#include <cmath>
#include <exception>
#include <iostream>

namespace {

    // Geometria della ruota del timone (metri, nel riferimento locale del timone).
    constexpr float kBaseHeight = 1.3f;   // altezza del basamento
    constexpr float kBaseHalf = 0.25f;  // semi-lato del basamento
    constexpr float kWheelHeight = 1.05f;  // quota del mozzo
    constexpr float kWheelZ = 0.45f;  // posizione del mozzo davanti al basamento
    constexpr float kRimRadius = 0.45f;  // raggio esterno del cerchio
    constexpr float kRimThickness = 0.2f;   // scala del toro lungo il suo asse
    constexpr float kHandleRadius = 0.58f;  // distanza delle impugnature dal mozzo
    constexpr float kSpokeHalfWidth = 0.025f;
    constexpr int   kBarCount = 4;          // 4 barre passanti = 8 raggi
    constexpr int   kHandleCount = 8;
    constexpr float kTorusOuter = 1.35f;    // R + r del toro unitario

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

    /// Posiziona barre e impugnature in funzione dell'angolo della ruota.
    void layoutHelmWheel(Scene& scene, const Helm& helm, float angleDeg) {
        Object& object = scene.object(helm.object);
        const glm::vec3 hub(0.0f, kWheelHeight, kWheelZ);

        // Barre: cubi lunghi lungo X locale, ruotati attorno a Z passando dal mozzo.
        for (std::size_t i = 0; i < helm.bars.size(); ++i) {
            const float a = angleDeg + 180.0f * static_cast<float>(i) / helm.bars.size();
            object.instances[helm.bars[i]].setTRS(
                hub, glm::vec3(0.0f, 0.0f, a),
                glm::vec3(kHandleRadius, kSpokeHalfWidth, kSpokeHalfWidth));
        }

        // Impugnature: cilindri paralleli all'asse Z, sul bordo della ruota.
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

}

Materials loadMaterials(TextureLibrary& textures) {
    using namespace GaleoneConfig;
    const std::shared_ptr<Texture2D> wood = loadTexture(textures, kDeckTexture);
    const std::shared_ptr<Texture2D> water = loadTexture(textures, kSeaTexture);
    const std::shared_ptr<Texture2D> waterNormal = loadTexture(textures, kSeaNormalTexture);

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

    // Scafo: legno scuro, texture ripetuta per non stirarla sulle facce lunghe.
    m.hull.color = glm::vec3(0.45f, 0.32f, 0.20f);
    m.hull.specular = 0.08f;
    m.hull.shininess = 10.0f;
    m.hull.texture = wood;
    m.hull.tiling = glm::vec2(2.0f, 6.0f);

    // Castello di prua e cassero.
    m.castle.color = glm::vec3(0.60f, 0.45f, 0.30f);
    m.castle.specular = 0.1f;
    m.castle.shininess = 8.0f;
    m.castle.texture = wood;
    m.castle.tiling = glm::vec2(4.0f, 1.0f);

    m.crate.color = glm::vec3(0.55f, 0.38f, 0.22f);
    m.crate.specular = 0.15f;
    m.crate.shininess = 10.0f;

    // Mare: texture colore + normal map che scorrono. Il riflesso e' marcato
    // perche' le normali perturbate fanno brillare le onde sotto le due luci.
    m.sea.color = glm::vec3(1.0f);
    m.sea.specular = 0.6f;
    m.sea.shininess = 90.0f;
    m.sea.texture = water;
    m.sea.tiling = glm::vec2(kSeaTiling);
    m.sea.normalTexture = waterNormal;
    m.sea.normalStrength = kSeaNormalStrength;
    m.sea.scroll = kSeaScroll;

    // Legno scuro e chiaro del timone e degli alberi: opachi.
    m.woodDark.color = glm::vec3(0.32f, 0.20f, 0.10f);
    m.woodDark.specular = 0.08f;
    m.woodDark.shininess = 12.0f;
    m.woodDark.texture = wood;

    m.woodLight.color = glm::vec3(0.70f, 0.50f, 0.28f);
    m.woodLight.specular = 0.12f;
    m.woodLight.shininess = 16.0f;
    m.woodLight.texture = wood;

    // Ottone: riflesso forte e stretto.
    m.brass.color = glm::vec3(0.85f, 0.64f, 0.22f);
    m.brass.specular = 0.9f;
    m.brass.shininess = 80.0f;

    // Vele: bianche e quasi opache.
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
    // Tiling e scorrimento valgono sia per la texture sia per la normal map.
    instance.material.uvTiling = paint.tiling;
    instance.material.uvScroll = paint.scroll;
    if (paint.normalTexture) {
        instance.material.useNormalMap = true;
        instance.material.normalTexture = paint.normalTexture;
        instance.material.normalStrength = paint.normalStrength;
    }
}

std::size_t addShapePart(BuildContext& ctx, std::size_t objectId, std::size_t geometry,
    const std::string& name, const Paint& paint) {
    const std::size_t part = ctx.scene.addPart(objectId, geometry, name);
    applyPaint(ctx.scene.object(objectId).instances[part], paint);
    return part;
}

std::size_t addDecor(BuildContext& ctx, const std::string& name,
    const glm::vec3& center, const glm::vec3& size,
    const Paint& paint) {
    // Scala e posizione ricavate dai bounds della geometria:
    // il risultato occupa esattamente `size` metri centrato in `center`.
    const Geometry& g = ctx.scene.geometry(ctx.geo.cube);
    const glm::vec3 extent = g.boundsMax() - g.boundsMin();
    const glm::vec3 localCenter = 0.5f * (g.boundsMax() + g.boundsMin());
    const glm::vec3 scale = size / extent;

    const std::size_t id = ctx.scene.addObject(name);
    const std::size_t part = addShapePart(ctx, id, ctx.geo.cube, name, paint);
    ctx.scene.object(id).instances[part].setTRS(center - scale * localCenter,
        glm::vec3(0.0f), scale);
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
    int levels, float shrink, const Paint& paint,
    float direction, bool solid) {
    glm::vec3 center = baseCenter;
    glm::vec3 size = baseSize;
    for (int i = 0; i < levels; ++i) {
        const std::string levelName = name + " " + std::to_string(i + 1);
        if (solid) addSolid(ctx, levelName, center, size, paint);
        else       addDecor(ctx, levelName, center, size, paint);
        center.y += direction * size.y;   // il livello successivo poggia sul precedente
        size.x *= shrink;
        size.z *= shrink;
    }
}

glm::vec3 addTaperedBeam(BuildContext& ctx, const std::string& name,
    const glm::vec3& start, int axis, float direction,
    glm::vec3 size, int count,
    float crossShrink, float lengthShrink,
    const Paint& paint, bool solid) {
    glm::vec3 end = start;
    for (int i = 0; i < count; ++i) {
        // Il pezzo parte da `end` e si estende per size[axis] lungo la direzione.
        glm::vec3 center = end;
        center[axis] += direction * size[axis] * 0.5f;

        const std::string pieceName = name + " " + std::to_string(i + 1);
        if (solid) addSolid(ctx, pieceName, center, size, paint);
        else       addDecor(ctx, pieceName, center, size, paint);

        end[axis] += direction * size[axis];
        // Il pezzo successivo e' piu' sottile (sezione) e un po' piu' corto.
        for (int k = 0; k < 3; ++k)
            size[k] *= (k == axis) ? lengthShrink : crossShrink;
    }
    return end;
}

std::size_t addTriangleSail(BuildContext& ctx, const std::string& name,
    const glm::vec3& baseCenter, float width, float height,
    float thickness, const Paint& paint) {
    // La piramide unitaria ha base a y = 0 (x, z in [-1,1]) e apice a y = 1:
    // schiacciata in z e' un triangolo isoscele sottile.
    const std::size_t id = ctx.scene.addObject(name);
    const std::size_t part = addShapePart(ctx, id, ctx.geo.pyramid, name, paint);
    ctx.scene.object(id).instances[part].setTRS(
        baseCenter, glm::vec3(0.0f),
        glm::vec3(width * 0.5f, height, thickness * 0.5f));
    return id;
}

std::size_t addModel(BuildContext& ctx, const ModelSpec& spec) {
    Scene& scene = ctx.scene;

    std::size_t id = kNoObject;
    try {
        ObjLoader::loadInto(scene, ctx.textures, spec.path, true);
        id = scene.objectCount() - 1;
    }
    catch (const std::exception& e) {
        std::cerr << "Modello non caricato (" << spec.path << "): " << e.what() << '\n';
        return kNoObject;
    }

    Object& object = scene.object(id);
    object.name = spec.name;

    // 1. Orientamento e misura: con scala 1 si legge l'altezza reale dopo la rotazione.
    object.setTRS(glm::vec3(0.0f), spec.rotationDeg, glm::vec3(1.0f));
    AABB bounds = computeObjectBounds(scene, id);
    const float height = bounds.max.y - bounds.min.y;
    if (height < 1e-6f) {
        std::cerr << "Modello non valido (altezza nulla): " << spec.path << '\n';
        scene.removeObject(id);
        return kNoObject;
    }

    // 2. Scala uniforme per ottenere l'altezza voluta.
    const float scale = spec.height / height;
    object.setTRS(glm::vec3(0.0f), spec.rotationDeg, glm::vec3(scale));

    // 3. La traslazione e' la trasformazione piu' esterna: sposta i bounds senza deformarli.
    //    Centro in (x, z), base alla quota richiesta.
    bounds = computeObjectBounds(scene, id);
    const glm::vec3 center = 0.5f * (bounds.min + bounds.max);
    object.position = glm::vec3(spec.position.x - center.x,
        spec.position.y - bounds.min.y,
        spec.position.z - center.z);
    object.updateModelMatrix();

    // 4. Colore e texture restano quelli del .mtl; opzionalmente si regola il riflesso.
    if (spec.overrideSpecular) {
        for (Instance& part : object.instances) {
            part.material.specularColor = glm::vec3(spec.specular);
            part.material.shininess = spec.shininess;
        }
    }

    // 5. Un solo AABB, calcolato con la trasformazione finale.
    if (spec.solid) ctx.collisions.addBounds(scene, id);
    return id;
}

std::size_t addModelCopy(BuildContext& ctx, std::size_t sourceObject,
    const std::string& name, float x, float z, bool solid) {
    Scene& scene = ctx.scene;

    // duplicateObject copia l'Object: le Geometry restano condivise.
    const std::size_t id = scene.duplicateObject(sourceObject);
    Object& copy = scene.object(id);
    copy.name = name;

    // Sposta la copia in modo che il centro dei bounds cada in (x, z).
    const AABB bounds = computeObjectBounds(scene, id);
    const glm::vec3 center = 0.5f * (bounds.min + bounds.max);
    copy.position.x += x - center.x;
    copy.position.z += z - center.z;
    copy.updateModelMatrix();

    if (solid) ctx.collisions.addBounds(scene, id);
    return id;
}

void setHelmAngle(Scene& scene, Helm& helm, float angleDeg) {
    if (helm.object == kNoObject) return;
    helm.angleDeg = std::fmod(angleDeg, 360.0f);
    layoutHelmWheel(scene, helm, helm.angleDeg);
}

void buildDeck(BuildContext& ctx, const Materials& m) {
    using namespace GaleoneConfig;
    // Il pavimento non e' un ostacolo: il test di collisione ignora cio' che sta sotto i piedi.
    addDecor(ctx, "Ponte",
        glm::vec3(0.0f, -kDeckThickness * 0.5f, 0.0f),
        glm::vec3(2 * kDeckHalfWidth, kDeckThickness, 2 * kDeckHalfLength),
        m.deck);
}

void buildHull(BuildContext& ctx, const Materials& m) {
    using namespace GaleoneConfig;
    // Semipiramide rovesciata: il primo gradone sta subito sotto il ponte,
    // poi ogni gradone e' piu' stretto del precedente (direzione -1, non collidabile).
    const glm::vec3 size(2 * kDeckHalfWidth * kHullFirstScaleX,
        kHullLevelHeight,
        2 * kDeckHalfLength * kHullFirstScaleZ);
    const glm::vec3 center(0.0f, -kDeckThickness - kHullLevelHeight * 0.5f, 0.0f);
    addStepPyramid(ctx, "Scafo", center, size, kHullLevels, kHullShrink,
        m.hull, -1.0f, false);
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

void buildCastles(BuildContext& ctx, const Materials& m) {
    using namespace GaleoneConfig;
    // Due semipiramidi (verso l'alto) alle estremita' del ponte, dentro le murate.
    // La camera ha quota fissa: sono ostacoli, non si salgono.
    const float width = 2 * kDeckHalfWidth - 2 * kWallThickness;
    const float centerZ = kDeckHalfLength - kWallThickness - kCastleDepth * 0.5f;
    const glm::vec3 size(width, kCastleLevelHeight, kCastleDepth);
    const float centerY = kCastleLevelHeight * 0.5f;

    addStepPyramid(ctx, "Cassero", glm::vec3(0.0f, centerY, centerZ), size,
        kCastleLevels, kCastleShrink, m.castle);
    addStepPyramid(ctx, "Castello di prua", glm::vec3(0.0f, centerY, -centerZ), size,
        kCastleLevels, kCastleShrink, m.castle);
}

void buildCrates(BuildContext& ctx, const Materials& m) {
    addSolid(ctx, "Cassa grande", glm::vec3(-1.5f, 0.5f, -3.0f), glm::vec3(1.0f), m.crate);
    addSolid(ctx, "Cassa piccola", glm::vec3(1.8f, 0.3f, 1.0f), glm::vec3(0.6f), m.crate);
}

void buildSea(BuildContext& ctx, const Materials& m) {
    using namespace GaleoneConfig;
    // Decorativo: niente collisioni. Spessore 0.1, superficie a kSeaTop.
    addDecor(ctx, "Mare", glm::vec3(0.0f, kSeaTop - 0.05f, 0.0f),
        glm::vec3(400.0f, 0.1f, 400.0f), m.sea);
}

Helm buildHelm(BuildContext& ctx, const Materials& m) {
    using namespace GaleoneConfig;
    Scene& scene = ctx.scene;
    const SharedGeometry& geo = ctx.geo;

    Helm helm;
    helm.object = scene.addObject("Timone");
    const std::size_t id = helm.object;

    // Basamento: scatola in legno scuro, appoggiata sul ponte (origine locale a terra).
    const std::size_t base = addShapePart(ctx, id, geo.cube, "Basamento", m.woodDark);
    scene.object(id).instances[base].setTRS(
        glm::vec3(0.0f, kBaseHeight * 0.5f, 0.0f), glm::vec3(0.0f),
        glm::vec3(kBaseHalf, kBaseHeight * 0.5f, kBaseHalf));

    // Asse: cilindro (asse Y) ruotato di 90 gradi attorno a X, quindi parallelo a Z.
    const std::size_t axle = addShapePart(ctx, id, geo.cylinder, "Asse", m.brass);
    scene.object(id).instances[axle].setTRS(
        glm::vec3(0.0f, kWheelHeight, 0.3f), glm::vec3(90.0f, 0.0f, 0.0f),
        glm::vec3(0.05f, 0.3f, 0.05f));

    // Cerchio: toro ruotato nel piano XY. La scala non uniforme (xz diverso da y)
    // rende il cerchio sottile: la normal matrix tiene corrette le normali.
    const std::size_t rim = addShapePart(ctx, id, geo.torus, "Cerchio", m.woodLight);
    const float rimScale = kRimRadius / kTorusOuter;
    scene.object(id).instances[rim].setTRS(
        glm::vec3(0.0f, kWheelHeight, kWheelZ), glm::vec3(90.0f, 0.0f, 0.0f),
        glm::vec3(rimScale, kRimThickness, rimScale));

    // Raggi e impugnature: il loro TRS dipende dall'angolo, vedi layoutHelmWheel().
    for (int i = 0; i < kBarCount; ++i)
        helm.bars.push_back(addShapePart(ctx, id, geo.cube,
            "Barra " + std::to_string(i + 1), m.woodLight));
    for (int i = 0; i < kHandleCount; ++i)
        helm.handles.push_back(addShapePart(ctx, id, geo.cylinder,
            "Impugnatura " + std::to_string(i + 1), m.brass));
    layoutHelmWheel(scene, helm, 0.0f);

    // Posizione nel mondo (nessuna rotazione: gli AABB restano esatti).
    scene.object(id).setTRS(kHelmPosition);

    // Collisioni: basamento e cerchio (calcolati con la trasformazione finale).
    // Il cerchio e' simmetrico, quindi il suo AABB non cambia quando la ruota gira.
    ctx.collisions.addInstance(scene, id, base);
    ctx.collisions.addInstance(scene, id, rim);
    return helm;
}

void buildRudder(BuildContext& ctx, const Materials& m) {
    using namespace GaleoneConfig;
    // Pala del timone: un'unica scatola appesa dietro la poppa, sottile in X.
    // Decorativa: sta fuori dal ponte.
    addDecor(ctx, "Pala del timone",
        glm::vec3(0.0f, -1.0f, kDeckHalfLength + 0.2f),
        glm::vec3(0.18f, 2.6f, 0.8f), m.woodDark);
}

void buildBellStand(BuildContext& ctx, const Materials& m) {
    using namespace GaleoneConfig;
    const glm::vec3& p = kBellStandPosition;

    // Palo verticale strettissimo.
    addSolid(ctx, "Palo campana",
        glm::vec3(p.x, kBellStandHeight * 0.5f, p.z),
        glm::vec3(0.08f, kBellStandHeight, 0.08f), m.woodDark);

    // Traversino orizzontale corto, subito sopra il palo e sporgente verso il timone.
    addSolid(ctx, "Traversino campana",
        glm::vec3(p.x - 0.225f, kBellStandHeight + 0.04f, p.z),
        glm::vec3(0.55f, 0.08f, 0.08f), m.woodDark);
}

void buildBowsprit(BuildContext& ctx, const Materials& m) {
    using namespace GaleoneConfig;
    // 4 pezzi in fila verso -Z, partendo dal castello di prua: ognuno piu' sottile
    // (x0.8) e un po' piu' corto (x0.9) del precedente. Decorativo: fuori dal ponte.
    addTaperedBeam(ctx, "Bompresso",
        glm::vec3(0.0f, kBowspritHeight, kBowspritStartZ),
        2, -1.0f,
        glm::vec3(kBowspritThickness, kBowspritThickness, kBowspritLength),
        kBowspritPieces, 0.8f, 0.9f, m.woodDark, false);
}

void buildMasts(BuildContext& ctx, const Materials& m) {
    using namespace GaleoneConfig;
    const glm::vec3 mastSize(kMastThickness, kMastBaseHeight, kMastThickness);

    // Albero di poppa: stessa forma del bompresso ma in verticale, con vela quadra.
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

    // Albero di prua, con vela triangolare (piramide schiacciata).
    top = addTaperedBeam(ctx, "Albero prua",
        glm::vec3(0.0f, 0.0f, kForeMastZ),
        1, 1.0f, mastSize, kMastPieces, 0.8f, 0.9f,
        m.woodDark, true);
    const float foreBase = 2.6f;                    // sopra la testa del visitatore
    const float foreHeight = (top.y - 0.6f) - foreBase;
    addTriangleSail(ctx, "Vela triangolare",
        glm::vec3(0.0f, foreBase, kForeMastZ + 0.25f),
        3.2f, foreHeight, 0.05f, m.sail);
}

void buildModels(BuildContext& ctx) {
    using namespace GaleoneConfig;

    // Barile: materiale preso interamente dal .mtl.
    const ModelSpec barrel{
        kBarrelModel, "Barile 1",
        glm::vec3(2.6f, 0.0f, -4.5f), 0.9f,
        glm::vec3(0.0f), true,
        false, 0.0f, 0.0f
    };

    // Campana: appesa sotto il traversino del supporto. Colore dal .mtl,
    // riflesso forzato a ottone lucido per il confronto Phong/Blinn-Phong.
    const ModelSpec bell{
        kBellModel, "Campana",
        glm::vec3(kBellStandPosition.x - 0.3f, kBellStandHeight - kBellHeight,
                  kBellStandPosition.z),
        kBellHeight,
        glm::vec3(0.0f), true,
        true, 1.0f, 90.0f
    };

    // Il file OBJ del barile e' letto una volta sola: gli altri sono copie
    // che condividono le stesse Geometry.
    const std::size_t first = addModel(ctx, barrel);
    if (first != kNoObject) {
        for (std::size_t i = 0; i < kExtraBarrelCount; ++i)
            addModelCopy(ctx, first, "Barile " + std::to_string(i + 2),
                kExtraBarrels[i].x, kExtraBarrels[i].y, true);
    }

    addModel(ctx, bell);
}

GaleoneState buildGaleone(BuildContext& ctx) {
    const Materials m = loadMaterials(ctx.textures);
    GaleoneState state;

    buildDeck(ctx, m);
    buildHull(ctx, m);
    buildBulwarks(ctx, m);
    buildCastles(ctx, m);
    buildCrates(ctx, m);
    state.helm = buildHelm(ctx, m);
    buildRudder(ctx, m);
    buildBellStand(ctx, m);
    buildBowsprit(ctx, m);
    buildMasts(ctx, m);
    buildModels(ctx);
    if (GaleoneConfig::kShowSea) buildSea(ctx, m);
    return state;
}
