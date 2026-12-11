#pragma once
#include "GaleoneTypes.h"

/// Configura il materiale dell'acqua (texture diffuse + normal map + scorrimento UV).
Paint createSeaMaterial(TextureLibrary& textures);

/// Costruisce il piano del mare attorno al galeone.
void buildSea(BuildContext& ctx);
