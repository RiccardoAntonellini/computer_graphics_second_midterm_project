#include "GaleoneSea.h"
#include "GaleoneMaterials.h"
#include "GaleoneBuilder.h"
#include "config.h"

/*
 * ============================================================================
 * FUNZIONAMENTO DELLA NORMAL MAP SUL MARE (SPIEGAZIONE TECNICA)
 * ============================================================================
 * Il mare e' geometricamente un singolo parallelepipedo piatto (2 triangoli
 * sulla faccia superiore). Per simulare migliaia di increspature senza
 * suddividere la mesh in milioni di vertici, usiamo il Normal Mapping:
 *
 * 1. COSA CONTIENE LA NORMAL TEXTURE (water_normal.jpg):
 *    Ogni texel non rappresenta un colore visibile, ma un vettore normale
 *    N = (Nx, Ny, Nz) codificato nei canali (R, G, B) in Tangent Space:
 *      - R (X) e G (Y): pendenza laterale dell'onda (0.5 = pendenza zero).
 *      - B (Z): altezza perpendicolare alla superficie (vicino a 1.0, motivo
 *        per cui le normal map appaiono prevalentemente blu-violette).
 *    Nel fragment shader i valori [0, 1] vengono rimappati in [-1, +1] tramite:
 *        vec3 n = texture(normalMap, uv).rgb * 2.0 - 1.0;
 *
 * 2. INTENSITA' DEL RILIEVO (normalStrength):
 *    Il parametro `normalStrength` scala le componenti tangenziali (X, Y)
 *    prima di rinormalizzare il vettore:
 *        n.xy *= normalStrength;
 *        n = normalize(n);
 *    - Valori > 1.0 accentuano le creste delle onde (mare piu' mosso).
 *    - Valori = 0.0 appiattiscono le normali (torna un piano liscio).
 *    - Valori < 0.0 invertono concavita' e convessita' delle onde.
 *
 * 3. TILING E UV SCROLLING (Animazione senza CPU):
 *    - `uvTiling = 80.0`: ripete la texture 80 volte sui 400m del piano
 *      (1 ripetizione ogni 5 metri), evitando che le onde risultino gigantesche.
 *    - `uvScroll = (0.02, 0.008)`: nello shader le coordinate UV vengono
 *      traslate in funzione del tempo (`uv * uvTiling + uvScroll * time`).
 *      Questo sposta sia il colore diffuso sia la normal map contemporaneamente,
 *      creando l'illusione del moto ondoso a costo zero per la CPU.
 *
 * 4. INTERAZIONE CON LA LUCE SPECULARE (Phong / Blinn-Phong):
 *    Poiche' la normale cambia ad ogni pixel, il vettore di riflessione
 *    varia continuamente. Impostando `specular = 0.6` e `shininess = 90.0`
 *    (riflesso stretto e intenso), le creste orientate verso la fonte luminosa
 *    generano il tipico scintillio dinamico sull'acqua.
 * ============================================================================
 */

Paint createSeaMaterial(TextureLibrary& textures) {
    using namespace GaleoneConfig;

    Paint sea;
    sea.color = glm::vec3(1.0f);
    sea.specular = 0.6f;   // Riflesso marcato sulle creste delle onde
    sea.shininess = 90.0f;  // Esponente alto = punti luce stretti e brillanti

    // 1. Texture colore base (albedo dell'acqua)
    sea.texture = loadTextureSafe(textures, Assets::kSeaTexture);

    // 2. Normal Map: perturba la normale per-pixel simulando le onde
    sea.normalTexture = loadTextureSafe(textures, Assets::kSeaNormalTexture);
    sea.normalStrength = Sea::kSeaNormalStrength;

    // 3. Ripetizione spaziale (Tiling) e scorrimento temporale (Scroll)
    //    Entrambi vengono applicati sia alla diffuseTexture sia alla normalTexture.
    sea.tiling = glm::vec2(Sea::kSeaTiling);
    sea.scroll = Sea::kSeaScroll;

    return sea;
}

void buildSea(BuildContext& ctx) {
    using namespace GaleoneConfig::Sea;
    if (!kShowSea) return;

    const Paint seaPaint = createSeaMaterial(ctx.textures);

    // Piano decorativo (nessuna collisione): faccia superiore esattamente a kSeaTop.
    addDecor(ctx, "Mare",
        glm::vec3(0.0f, kSeaTop - kSeaThickness * 0.5f, 0.0f),
        glm::vec3(kSeaSize, kSeaThickness, kSeaSize),
        seaPaint);
}
