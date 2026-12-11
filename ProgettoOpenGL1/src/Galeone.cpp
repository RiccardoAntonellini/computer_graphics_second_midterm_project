#include "Galeone.h"

GaleoneState buildGaleone(BuildContext& ctx) {
    const Materials m = loadMaterials(ctx.textures);
    GaleoneState state;

    // Struttura della nave
    buildDeck(ctx, m);
    buildHull(ctx, m);
    buildBulwarks(ctx, m);
    buildCastles(ctx, m);
    buildCrates(ctx, m);

    // Timone e meccanica
    state.helm = buildHelm(ctx, m);
    buildRudder(ctx, m);

    // Alberatura e arredi
    buildBellStand(ctx, m);
    buildBowsprit(ctx, m);
    buildMasts(ctx, m);
    buildModels(ctx);

    // Ambiente marino (modulo isolato con Normal Map)
    buildSea(ctx);

    return state;
}