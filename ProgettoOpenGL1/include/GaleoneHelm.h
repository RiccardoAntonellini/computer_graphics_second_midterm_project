#pragma once
#include "GaleoneTypes.h"

Helm buildHelm(BuildContext& ctx, const Materials& m);

void setHelmAngle(Scene& scene, Helm& helm, float angleDeg);
