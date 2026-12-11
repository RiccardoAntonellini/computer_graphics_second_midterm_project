#pragma once
#include "config.h"
#include "GaleoneTypes.h"
#include "GaleoneMaterials.h"
#include "GaleoneBuilder.h"
#include "GaleoneSea.h"
#include "GaleoneHelm.h"
#include "GaleoneSections.h"

/// Costruisce l'intero galeone (nave + mare) e restituisce lo stato animabile.
GaleoneState buildGaleone(BuildContext& ctx);